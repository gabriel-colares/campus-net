// Testes do RF5 (alunos mais influentes).
// Rodar: cmake --build build && ctest --test-dir build --output-on-failure
#include "algoritmos/influence.hpp"
#include <cassert>
#include <cstdio>
#include <random>
#include <vector>

// Ranking por força bruta (seleção), do mais para o menos influente.
static std::vector<int> BruteRanking(const std::vector<int>& f) {
    int n = static_cast<int>(f.size());
    std::vector<int> ids(n);
    for (int i = 0; i < n; ++i) ids[i] = i;
    for (int i = 0; i < n; ++i) {
        int best = i;
        for (int j = i + 1; j < n; ++j) {
            int a = ids[j], b = ids[best];
            if (f[a] > f[b] || (f[a] == f[b] && a < b)) best = j;
        }
        int tmp = ids[i]; ids[i] = ids[best]; ids[best] = tmp;
    }
    return ids;
}

static std::vector<int> Prefix(const std::vector<int>& v, int k) {
    if (k <= 0) return {};
    if (k > static_cast<int>(v.size())) k = static_cast<int>(v.size());
    return std::vector<int>(v.begin(), v.begin() + k);
}

int main() {
    // 1. Exemplo do enunciado: o aluno 2 tem 3 seguidores, os outros nenhum.
    std::vector<int> ex{0, 0, 3, 0, 0};
    assert((TopK(ex, 1) == std::vector<int>{2}));
    assert((TopK(ex, 3) == std::vector<int>{2, 0, 1}));  // empate: menor id primeiro
    assert((FullRanking(ex) == std::vector<int>{2, 0, 1, 3, 4}));

    // 2. Casos-limite: K = 0, K negativo, K > n, nenhum aluno, todos empatados.
    assert(TopK(ex, 0).empty() && TopK(ex, -2).empty());
    assert((TopK(ex, 10) == std::vector<int>{2, 0, 1, 3, 4}));
    assert(TopK({}, 3).empty() && FullRanking({}).empty());
    assert((TopK({7, 7, 7}, 2) == std::vector<int>{0, 1}));

    // 3. Aleatório: TopK = prefixo do ranking completo = força bruta.
    std::mt19937 rng(5);
    for (int t = 0; t < 300; ++t) {
        int n = static_cast<int>(rng() % 60);
        std::vector<int> f(n);
        for (int& x : f) x = static_cast<int>(rng() % 6);
        std::vector<int> brute = BruteRanking(f);
        assert(FullRanking(f) == brute);
        int k = static_cast<int>(rng() % 70) - 3;
        assert(TopK(f, k) == Prefix(brute, k));
    }

    // 4. Novo seguidor que tira alguém do Top-K, sem reconstruir.
    InfluenceRanking r({5, 4, 3, 2, 1}, 2);
    assert((r.CurrentTopK() == std::vector<int>{0, 1}));
    r.AddFollower(4); r.AddFollower(4); r.AddFollower(4);  // aluno 4: 1 -> 4 (empata com 1)
    assert((r.CurrentTopK() == std::vector<int>{0, 1}));    // empate: id 1 < id 4
    r.AddFollower(4);                                        // aluno 4: 5 (empata com 0)
    assert((r.CurrentTopK() == std::vector<int>{0, 4}));
    r.AddFollower(4);                                        // aluno 4: 6, passa o 0
    assert((r.CurrentTopK() == std::vector<int>{4, 0}) && r.Followers(4) == 6);

    // 5. Aleatório dinâmico: depois de cada novo seguidor, igual à força bruta.
    for (int t = 0; t < 100; ++t) {
        int n = 1 + static_cast<int>(rng() % 30);
        int k = 1 + static_cast<int>(rng() % 35);
        std::vector<int> f(n);
        for (int& x : f) x = static_cast<int>(rng() % 4);
        InfluenceRanking dyn(f, k);
        for (int step = 0; step < 100; ++step) {
            int id = static_cast<int>(rng() % n);
            ++f[id];
            dyn.AddFollower(id);
            assert(dyn.CurrentTopK() == Prefix(BruteRanking(f), k));
        }
    }

    // Seguidores distintos: "S x x" e linhas repetidas não contam.
    std::vector<int> g = CountFollowers(3, {{0, 1}, {0, 1}, {1, 1}, {2, 1}});
    assert(g[1] == 2 && g[0] == 0 && g[2] == 0);
    assert(CountFollowers(2, {}).size() == 2);

    std::puts("teste_influence: OK");
    return 0;
}
