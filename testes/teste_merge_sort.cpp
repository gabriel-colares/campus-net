// Testes do mergesort genérico.
// Rodar: cmake --build build && ctest --test-dir build --output-on-failure
#include "algoritmos/merge_sort.hpp"
#include <cassert>
#include <cstdio>
#include <random>
#include <string>
#include <vector>

struct Pair {
    int key;
    int order;  // posição original, para conferir a estabilidade
};

int main() {
    // 1. Casos-limite: vazio e um elemento.
    std::vector<int> empty;
    assert(MergeSort(empty) == 0 && empty.empty());
    std::vector<int> one{7};
    assert(MergeSort(one) == 0 && one[0] == 7);

    // 2. Já ordenado: 0 inversões. Invertido: n(n-1)/2.
    std::vector<int> sorted{1, 2, 3, 4, 5};
    assert(MergeSort(sorted) == 0);
    std::vector<int> reversed{5, 4, 3, 2, 1};
    assert(MergeSort(reversed) == 10);
    assert((reversed == std::vector<int>{1, 2, 3, 4, 5}));

    // 3. Estabilidade: chaves iguais mantêm a ordem original.
    std::vector<Pair> pairs{{2, 0}, {1, 1}, {2, 2}, {1, 3}, {2, 4}};
    MergeSort(pairs, [](const Pair& x, const Pair& y) { return x.key < y.key; });
    assert(pairs[0].order == 1 && pairs[1].order == 3);
    assert(pairs[2].order == 0 && pairs[3].order == 2 && pairs[4].order == 4);

    // 4. Comparador diferente (ordem decrescente) e outro tipo (string).
    std::vector<std::string> words{"b", "c", "a"};
    MergeSort(words, [](const std::string& x, const std::string& y) { return x > y; });
    assert((words == std::vector<std::string>{"c", "b", "a"}));

    // 5. Aleatório: resultado ordenado e inversões iguais à força bruta.
    std::mt19937 rng(42);
    for (int t = 0; t < 300; ++t) {
        int n = static_cast<int>(rng() % 60);
        std::vector<int> v(n);
        for (int& x : v) x = static_cast<int>(rng() % 20);
        long long brute = 0;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                if (v[j] < v[i]) ++brute;
        long long inv = MergeSort(v);
        assert(inv == brute);
        for (int i = 1; i < n; ++i) assert(v[i - 1] <= v[i]);
    }

    std::puts("teste_merge_sort: OK");
    return 0;
}
