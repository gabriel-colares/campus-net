// influence.hpp
// RF5: alunos mais influentes (mais seguidores no grafo "segue").
//
// Referências:
//  - Material da disciplina EDA (Prof. Emmerson Santa Rita da Silva), Google Sala
//    de Aula: heap e heapsort (postagem de 19/10/2026) e heap mínimo no Código de
//    Huffman (18/11/2026).
//    testada contra força bruta e revisada pelo autor.
// Autor: Eduardo Bandeira

#ifndef INFLUENCE_HPP
#define INFLUENCE_HPP

#include <vector>

#include "estruturas/heap.hpp"

// Linha "S seguidor seguido" de relacoes.txt, com os alunos já como índices 0..n-1.
struct Follow {
    int follower;
    int followed;
};

// Número de seguidores distintos de cada aluno (ignora "S x x" e linhas repetidas).
// Complexidade: O(m lg m) pela ordenação com o mergesort, m = follows.size().
std::vector<int> CountFollowers(int n, const std::vector<Follow>& follows);

// Comparador do heap mínimo do Top-K: a é "pior" que b se tem menos seguidores
// ou, no empate, tem id maior (o desempate do enunciado favorece o menor id).
class WorseInfluence {
private:
    const std::vector<int>* followers_;

public:
    explicit WorseInfluence(const std::vector<int>& followers) : followers_(&followers) {}

    bool operator()(int a, int b) const {
        int fa = (*followers_)[a], fb = (*followers_)[b];
        return fa < fb || (fa == fb && a > b);
    }
};

// Os k alunos mais influentes, do mais para o menos influente.
// followers[i] = número de seguidores do aluno i. k <= 0 devolve vazio;
// k > n devolve todos os n alunos.
// Min-heap de tamanho k: a raiz é o pior dos k melhores até agora. Cada aluno
// é comparado com a raiz em O(1) e, se for melhor, entra no lugar dela em O(lg k).
// Complexidade: O(n lg k) tempo, O(n) espaço (vetor de posições do heap).
std::vector<int> TopK(const std::vector<int>& followers, int k);

// Ranking completo, do mais para o menos influente, por heapsort.
// Complexidade: Θ(n lg n).
std::vector<int> FullRanking(const std::vector<int>& followers);

// Top-K mantido sob inserção de novos seguidores, sem reconstruir o heap.
class InfluenceRanking {
private:
    std::vector<int> followers_;          // declarado antes de top_: top_ o referencia
    int k_;
    IndexedMinHeap<WorseInfluence> top_;  // os k melhores; raiz = pior deles

public:
    // Monta o Top-K inicial. Complexidade: O(n lg k).
    InfluenceRanking(const std::vector<int>& followers, int k);

    // top_ guarda um ponteiro para followers_: copiar quebraria essa ligação.
    InfluenceRanking(const InfluenceRanking&) = delete;
    InfluenceRanking& operator=(const InfluenceRanking&) = delete;

    // O aluno id ganhou um seguidor. Como o número de seguidores só aumenta:
    //  - se id já está no Top-K, só a posição dele no heap muda (Update);
    //  - se não está, ou entra no lugar da raiz (o pior do Top-K), ou nada muda.
    // Complexidade: O(lg k).
    void AddFollower(int id);

    int Followers(int id) const { return followers_[id]; }

    // Top-K atual, do mais para o menos influente. Complexidade: O(k lg k).
    std::vector<int> CurrentTopK() const;
};

#endif
