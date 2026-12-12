// communities.hpp
// RF4: comunidades dinâmicas. Processa as amizades em ordem cronológica com
// union-find e informa, ao fim de cada mês, o número de comunidades e o tamanho
// da maior. Também responde consultas e confere o resultado com a DFS.
//
// Referências:
//  - Vídeo "#05 Introdução ao c++ / Union Find ou Disjoint Set Union", Tamarutaca
//    Unifei (YouTube), base do union-find usado aqui (ver union_find.hpp).
//  - Material da disciplina EDA (Prof. Emmerson Santa Rita da Silva), Google Sala
//    de Aula: mergesort (postagem de 19/10/2026), usado para ordenar as datas.
//    testada contra força bruta e revisada pelo autor.
// Autor: Eduardo Bandeira

#ifndef COMMUNITIES_HPP
#define COMMUNITIES_HPP

#include <string>
#include <vector>

#include "estruturas/union_find.hpp"

// Amizade "A a b AAAA-MM-DD" de relacoes.txt.
struct Friendship {
    int a;
    int b;
    int year;
    int month;
    int day;
};

// Situação das comunidades ao fim de um mês que teve amizades novas.
struct MonthReport {
    int year;
    int month;
    int communities;  // número de comunidades (alunos isolados contam como 1)
    int largest;      // tamanho da maior comunidade
};

// Lê uma data "AAAA-MM-DD". Devolve false, sem alterar a saída, se o formato
// ou os valores forem inválidos (mês fora de 1..12, dia fora de 1..31).
bool ParseDate(const std::string& text, int& year, int& month, int& day);

// Processa as amizades e guarda o estado final para consultas.
class CommunityTracker {
private:
    int n_;                             // número de alunos
    UnionFind uf_;
    std::vector<MonthReport> reports_;

public:
    // n = número de alunos (ids 0..n-1). As amizades podem vir fora de ordem:
    // são ordenadas por data com o mergesort (estável). Amizades repetidas ou de
    // um aluno com ele mesmo não alteram nada. Só aparecem no relatório os meses
    // que tiveram pelo menos uma amizade.
    // Pré-condição: ids em 0..n-1 (validados pelo leitor).
    // Complexidade: O(m lg m) para ordenar + O(m α(n)) para as uniões.
    CommunityTracker(int n, std::vector<Friendship> friendships);

    // Relatório mês a mês, em ordem cronológica.
    const std::vector<MonthReport>& Reports() const { return reports_; }

    // X e Y estão na mesma comunidade ao final? Complexidade: O(α(n)) amortizado.
    bool SameCommunity(int x, int y) { return uf_.IsSameSet(x, y); }

    int NumCommunities() const { return uf_.NumSets(); }
    int LargestCommunity() const { return uf_.LargestSet(); }

    // Confere a partição final com os componentes calculados pela DFS:
    // labels[i] = componente do aluno i, com valores em 0..n-1. Devolve true se
    // os dois agrupam os alunos exatamente do mesmo jeito; false se labels tiver
    // tamanho diferente de n ou algum rótulo fora de 0..n-1.
    // Complexidade: O(n α(n)).
    bool MatchesComponents(const std::vector<int>& labels);
};

#endif
