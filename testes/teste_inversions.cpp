// Testes do RF8 (inversões entre rankings).
// Rodar: cmake --build build && ctest --test-dir build --output-on-failure
#include "algoritmos/inversions.hpp"
#include <cassert>
#include <cstdio>
#include <random>
#include <string>
#include <vector>

int main() {
    // 1. Rankings idênticos: 0. Totalmente invertidos: n(n-1)/2.
    std::vector<std::string> a{"AED1", "AED2", "EDA", "PAA"};
    std::vector<std::string> same = a;
    std::vector<std::string> rev{"PAA", "EDA", "AED2", "AED1"};
    long long inv = -1;
    assert(RankingInversions(a, same, inv) && inv == 0);
    assert(RankingInversions(a, rev, inv) && inv == 6);

    // 2. Uma troca de vizinhos: 1 inversão.
    std::vector<std::string> swap1{"AED1", "EDA", "AED2", "PAA"};
    assert(RankingInversions(a, swap1, inv) && inv == 1);
    assert(RankingInversionsBruteForce(a, swap1) == 1 && RankingInversionsBruteForce(a, rev) == 6);

    // 3. Entradas inválidas são recusadas e não alteram o resultado.
    inv = 99;
    std::vector<std::string> shorter{"AED1", "AED2"};
    std::vector<std::string> other{"AED1", "AED2", "EDA", "XYZ"};
    std::vector<std::string> repeated{"AED1", "AED1", "EDA", "PAA"};
    assert(!RankingInversions(a, shorter, inv));
    assert(!RankingInversions(a, other, inv));
    assert(!RankingInversions(a, repeated, inv));
    assert(!RankingInversions(repeated, a, inv));
    assert(inv == 99);

    // 4. Um item só.
    std::vector<std::string> single{"EDA"};
    assert(RankingInversions(single, single, inv) && inv == 0);

    // 5. Permutações aleatórias: mergesort igual à força bruta.
    std::mt19937 rng(7);
    for (int t = 0; t < 200; ++t) {
        int n = 1 + static_cast<int>(rng() % 200);
        std::vector<int> p(n);
        for (int i = 0; i < n; ++i) p[i] = i;
        for (int i = n - 1; i > 0; --i) {
            int j = static_cast<int>(rng() % (i + 1));
            int tmp = p[i]; p[i] = p[j]; p[j] = tmp;
        }
        assert(CountInversions(p) == CountInversionsBruteForce(p));
    }

    // 6. n grande invertido: o resultado passa do limite de int (exige long long).
    int n = 100000;
    std::vector<int> big(n);
    for (int i = 0; i < n; ++i) big[i] = n - i;
    assert(CountInversions(big) == 1LL * n * (n - 1) / 2);

    std::puts("teste_inversions: OK");
    return 0;
}
