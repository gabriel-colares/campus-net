// Testes do union-find (RF4).
// Rodar: cmake --build build && ctest --test-dir build --output-on-failure
// Com o código original do vídeo este arquivo NÃO compila: os métodos são privados,
// union_set devolve void e não existem NumSets, LargestSet e SetSize.
#include "estruturas/union_find.hpp"
#include <cassert>
#include <cstdio>
#include <cstdlib>

int main() {
    // 1. A classe precisa ser usável de fora (construtor e métodos públicos).
    UnionFind uf(5);

    // 2. RF4: começa com n comunidades, a maior com 1 aluno.
    assert(uf.NumSets() == 5);
    assert(uf.LargestSet() == 1);

    // 3. Exemplo de relacoes.txt do enunciado, mês a mês.
    assert(uf.UnionSet(0, 1) == true);   // fev
    assert(uf.UnionSet(1, 2) == true);
    assert(uf.NumSets() == 3 && uf.LargestSet() == 3);
    assert(uf.UnionSet(3, 4) == true);   // mar
    assert(uf.NumSets() == 2 && uf.LargestSet() == 3);
    assert(uf.UnionSet(2, 3) == true);   // abr
    assert(uf.NumSets() == 1 && uf.LargestSet() == 5);

    // 4. União repetida ou de um aluno com ele mesmo não altera a contagem.
    UnionFind r(3);
    assert(r.UnionSet(0, 1) == true);
    assert(r.UnionSet(1, 0) == false);
    assert(r.UnionSet(2, 2) == false);
    assert(r.NumSets() == 2 && r.LargestSet() == 2);

    // 5. Consultas de conectividade e tamanho.
    assert(r.IsSameSet(0, 1) && !r.IsSameSet(0, 2));
    assert(r.SetSize(0) == 2 && r.SetSize(2) == 1);

    // 6. Caso-limite: nenhum aluno.
    UnionFind vazio(0);
    assert(vazio.NumSets() == 0 && vazio.LargestSet() == 0);

    // 7. E2: os três modos precisam dar as mesmas comunidades.
    const int n = 2000;
    UnionFind naive(n, UnionFindMode::Naive);
    UnionFind byRank(n, UnionFindMode::ByRank);
    UnionFind full(n, UnionFindMode::ByRankWithCompression);
    std::srand(7);
    for (int op = 0; op < 5000; ++op) {
        int a = std::rand() % n;
        int b = std::rand() % n;
        bool joined = naive.UnionSet(a, b);
        assert(byRank.UnionSet(a, b) == joined && full.UnionSet(a, b) == joined);
        assert(naive.NumSets() == full.NumSets() && byRank.NumSets() == full.NumSets());
        assert(naive.LargestSet() == full.LargestSet() && byRank.LargestSet() == full.LargestSet());
        int c = std::rand() % n;
        int d = std::rand() % n;
        bool same = full.IsSameSet(c, d);
        assert(naive.IsSameSet(c, d) == same && byRank.IsSameSet(c, d) == same);
    }

    // 8. Pior caso do ingênuo: uniões em sequência viram uma lista de altura n.
    //    Com o laço no FindSet, n = 10^5 não estoura a pilha.
    const int big = 100000;
    UnionFind chain(big, UnionFindMode::Naive);
    for (int i = 0; i + 1 < big; ++i) {
        chain.UnionSet(i, i + 1);
    }
    assert(chain.NumSets() == 1 && chain.LargestSet() == big);
    assert(chain.IsSameSet(0, big - 1));

    std::puts("test_union_find: OK");
    return 0;
}