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

class union_find {
public:
    explicit union_find(int _n) {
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

    int find_set(int i) { return p[i] == i ? i : p[i] = find_set(p[i]); }

    bool is_same_set(int i, int j) {
        return find_set(i) == find_set(j);
    }

    // adaptação: devolve bool (true se juntou, false se já estavam juntos)
    bool union_set(int i, int j) {
        if (!is_same_set(i, j)) {
            int x = find_set(i);
            int y = find_set(j);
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

    int set_size(int i) { return sz[find_set(i)]; }     // adaptação: tamanho da comunidade de i
    int num_sets() const { return components; }         // adaptação: número de comunidades
    int largest_set() const { return largest; }         // adaptação: tamanho da maior

private:
    std::vector<int> p;     // p[i] = pai de i (p[i] == i significa que i é raiz)
    std::vector<int> rank;  // limite superior da altura da árvore (só vale nas raízes)
    std::vector<int> sz;    // tamanho do conjunto (só vale nas raízes)
    int n;
    int components;         // número de conjuntos disjuntos
    int largest;            // tamanho do maior conjunto
};

#endif
