// Testes do RF4 (comunidades dinâmicas).
// Rodar: cmake --build build && ctest --test-dir build --output-on-failure
#include "grafos/communities.hpp"
#include <cassert>
#include <cstdio>
#include <random>
#include <vector>

// Componentes por busca em profundidade simples (força bruta, só para o teste).
static std::vector<int> BruteLabels(int n, const std::vector<Friendship>& fs) {
    std::vector<std::vector<int>> adj(n);
    for (const Friendship& f : fs) { adj[f.a].push_back(f.b); adj[f.b].push_back(f.a); }
    std::vector<int> label(n, -1);
    int next = 0;
    for (int s = 0; s < n; ++s) {
        if (label[s] != -1) continue;
        std::vector<int> stack{s};
        label[s] = next;
        while (!stack.empty()) {
            int u = stack.back(); stack.pop_back();
            for (int v : adj[u]) if (label[v] == -1) { label[v] = next; stack.push_back(v); }
        }
        ++next;
    }
    return label;
}

int main() {
    // 1. Exemplo de relacoes.txt do enunciado (n = 5), mês a mês.
    std::vector<Friendship> ex{{0, 1, 2026, 2, 10}, {1, 2, 2026, 2, 20},
                               {3, 4, 2026, 3, 1}, {2, 3, 2026, 4, 15}};
    CommunityTracker t(5, ex);
    const std::vector<MonthReport>& r = t.Reports();
    assert(r.size() == 3);
    assert(r[0].year == 2026 && r[0].month == 2 && r[0].communities == 3 && r[0].largest == 3);
    assert(r[1].month == 3 && r[1].communities == 2 && r[1].largest == 3);
    assert(r[2].month == 4 && r[2].communities == 1 && r[2].largest == 5);
    assert(t.SameCommunity(0, 4) && t.NumCommunities() == 1 && t.LargestCommunity() == 5);

    // 2. Arquivo fora de ordem dá o mesmo relatório.
    std::vector<Friendship> shuffled{ex[3], ex[0], ex[2], ex[1]};
    CommunityTracker t2(5, shuffled);
    assert(t2.Reports().size() == 3 && t2.Reports()[0].communities == 3 && t2.Reports()[2].largest == 5);

    // 3. Virada de ano, amizade repetida e de um aluno com ele mesmo.
    std::vector<Friendship> year{{0, 1, 2026, 1, 5}, {1, 0, 2025, 12, 31}, {2, 2, 2026, 1, 9}};
    CommunityTracker t3(4, year);
    assert(t3.Reports().size() == 2);
    assert(t3.Reports()[0].year == 2025 && t3.Reports()[0].month == 12 && t3.Reports()[0].communities == 3);
    assert(t3.Reports()[1].year == 2026 && t3.Reports()[1].communities == 3);  // nada mudou
    assert(t3.SameCommunity(0, 1) && !t3.SameCommunity(2, 3));

    // 4. Sem amizades e sem alunos.
    CommunityTracker none(3, {});
    assert(none.Reports().empty() && none.NumCommunities() == 3 && none.LargestCommunity() == 1);
    CommunityTracker empty(0, {});
    assert(empty.Reports().empty() && empty.NumCommunities() == 0);

    // 5. Conferência com a DFS: rótulos certos, errados, fora do intervalo, tamanho errado.
    assert(t3.MatchesComponents({0, 0, 1, 2}));
    assert(t3.MatchesComponents({2, 2, 0, 1}));   // outros números, mesma partição
    assert(!t3.MatchesComponents({0, 1, 1, 2}));  // separa 0 e 1
    assert(!t3.MatchesComponents({0, 0, 1, 1}));  // junta 2 e 3
    assert(!t3.MatchesComponents({0, 0, 1, 9}));  // rótulo fora de 0..n-1
    assert(!t3.MatchesComponents({0, 0, 1}));     // tamanho errado

    // 6. Datas.
    int y = -1, m = -1, d = -1;
    assert(ParseDate("2026-03-01", y, m, d) && y == 2026 && m == 3 && d == 1);
    assert(!ParseDate("2026-13-01", y, m, d) && !ParseDate("2026-00-10", y, m, d));
    assert(!ParseDate("2026-03-32", y, m, d) && !ParseDate("2026/03/01", y, m, d));
    assert(!ParseDate("26-03-01", y, m, d) && !ParseDate("2026-3-01x", y, m, d));
    assert(y == 2026 && m == 3 && d == 1);  // entradas inválidas não alteram a saída

    // 7. Aleatório: contagem mensal e partição final contra força bruta.
    std::mt19937 rng(9);
    for (int t0 = 0; t0 < 200; ++t0) {
        int n = 1 + static_cast<int>(rng() % 30);
        int k = static_cast<int>(rng() % 40);
        std::vector<Friendship> fs;
        for (int i = 0; i < k; ++i) {
            int a = static_cast<int>(rng() % n), b = static_cast<int>(rng() % n);
            int month = 1 + static_cast<int>(rng() % 6), day = 1 + static_cast<int>(rng() % 28);
            fs.push_back({a, b, 2026, month, day});
        }
        CommunityTracker ct(n, fs);
        assert(ct.MatchesComponents(BruteLabels(n, fs)));
        for (const MonthReport& rep : ct.Reports()) {
            std::vector<Friendship> upTo;
            for (const Friendship& f : fs) if (f.month <= rep.month) upTo.push_back(f);
            std::vector<int> lab = BruteLabels(n, upTo);
            std::vector<int> size(n, 0);
            int comps = 0, largest = 0;
            for (int i = 0; i < n; ++i) { if (size[lab[i]]++ == 0) ++comps; }
            for (int s : size) if (s > largest) largest = s;
            assert(rep.communities == comps && rep.largest == largest);
        }
    }

    std::puts("teste_communities: OK");
    return 0;
}
