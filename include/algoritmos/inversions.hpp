// inversions.hpp
// RF8: inversões entre os rankings de dois alunos (divisão e conquista).
//
// Referências:
//  - Material da disciplina EDA (Prof. Emmerson Santa Rita da Silva), Google Sala
//    de Aula: mergesort (postagem de 19/10/2026), base da contagem de inversões.
//    testada contra força bruta e revisada pelo autor.
// Autor: Eduardo Bandeira

#ifndef INVERSIONS_HPP
#define INVERSIONS_HPP

#include <string>
#include <vector>

// Número de inversões de seq pelo mergesort. Complexidade: Θ(n lg n).
long long CountInversions(const std::vector<int>& seq);

// Número de inversões de seq testando todos os pares. Complexidade: Θ(n²).
long long CountInversionsBruteForce(const std::vector<int>& seq);

// Inversões entre os rankings a e b (mesmos itens, ordens possivelmente diferentes).
// Devolve false, sem alterar inversions, se os rankings tiverem tamanhos diferentes,
// itens diferentes ou itens repetidos.
// Complexidade: Θ(n lg n) (ordena a, busca binária para cada item de b, conta inversões).
bool RankingInversions(const std::vector<std::string>& a,
                       const std::vector<std::string>& b,
                       long long& inversions);

// Mesma contagem por força bruta, comparando as posições de todos os pares.
// Pré-condição: RankingInversions(a, b, ...) devolveu true. Complexidade: Θ(n²).
long long RankingInversionsBruteForce(const std::vector<std::string>& a,
                                      const std::vector<std::string>& b);

#endif
