// union_find.hpp
// Conjuntos disjuntos (union-find) usados no RF4 (comunidades dinâmicas).
// Baseado em: "#05 Introdução ao c++ / Union Find ou Disjoint Set Union",
// Tamarutaca Unifei (YouTube) - https://www.youtube.com/watch?v=cuezLZvnoms
// Autor: Eduardo Bandeira
//
// Os elementos são ids em [0, n). Validar os ids é responsabilidade de quem chama (leitor de arquivos).
// Linhas marcadas com "adaptação" não estão no vídeo: foram acrescentadas para o RF4.

#ifndef UNION_FIND_HPP
#define UNION_FIND_HPP

#include <vector>

class UnionFind {
private:
    std::vector<int> p;     // p[i] = pai de i (p[i] == i significa que i é raiz)
    std::vector<int> rank;  // limite superior da altura da árvore (só vale nas raízes)
    std::vector<int> sz;    // tamanho do conjunto (só vale nas raízes)
    int n;
    int components;         // número de conjuntos disjuntos
    int largest;            // tamanho do maior conjunto

public:
    explicit UnionFind(int _n) {
        n = _n;
        p.assign(n, 0);
        rank.assign(n, 0);
        sz.assign(n, 1);                    // adaptação: cada comunidade começa com 1 aluno
        components = n;                     // adaptação: começa com n comunidades
        largest = (n > 0) ? 1 : 0;          // adaptação: maior comunidade
        for (int i = 0; i < n; ++i) {
            p[i] = i;
        }
    }

    // Devolve a raiz (representante) da comunidade de i, com compressão de caminho:
    // na volta da recursão, cada nó do caminho passa a apontar direto para a raiz.
    // Invariante: p[i] é sempre um ancestral de i na mesma árvore.
    // Complexidade: O(α(n)) amortizado. A recursão tem no máximo lg n níveis,
    // porque a união por rank limita a altura da árvore.
    int FindSet(int i) { return p[i] == i ? i : p[i] = FindSet(p[i]); }

    bool IsSameSet(int i, int j) {
        return FindSet(i) == FindSet(j);
    }

    // Junta as comunidades de i e j (união por rank).
    // adaptação: devolve bool (true se juntou, false se já estavam juntos)
    // Invariante: o rank de uma raiz é um limite superior da altura da sua árvore,
    // e uma árvore de rank r tem pelo menos 2^r alunos (logo, rank <= lg n).
    // Complexidade: O(α(n)) amortizado (duas buscas + O(1)).
    bool UnionSet(int i, int j) {
        if (!IsSameSet(i, j)) {
            int x = FindSet(i);
            int y = FindSet(j);
            if (rank[x] > rank[y]) {
                p[y] = x;
                sz[x] += sz[y];                         // adaptação: tamanho fica na nova raiz
                if (sz[x] > largest) largest = sz[x];   // adaptação: atualiza a maior
            } else {
                p[x] = y;
                sz[y] += sz[x];                         // adaptação
                if (sz[y] > largest) largest = sz[y];   // adaptação
                if (rank[x] == rank[y]) {
                    ++rank[y];
                }
            }
            --components;                               // adaptação: uma comunidade a menos
            return true;                                // adaptação
        }
        return false;                                   // adaptação: nada muda
    }

    int SetSize(int i) { return sz[FindSet(i)]; }       // adaptação: tamanho da comunidade de i
    int NumSets() const { return components; }          // adaptação: número de comunidades
    int LargestSet() const { return largest; }          // adaptação: tamanho da maior
};

#endif