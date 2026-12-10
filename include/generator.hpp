// generator.hpp
// Gerador de instâncias (parte do Eduardo): relacoes.txt, eventos.txt e rankings.txt
// aleatórios, no formato da seção 4 do enunciado e aceitos por carregarDados
// (leitores.hpp). alunos.txt e grade.txt ficam com a parte do Gabriel; o programa
// gerador.cpp chama estas funções com os ids dos alunos que gerou.
//
// Cada função recebe o std::mt19937 já com a semente: a mesma semente gera os
// mesmos arquivos, o que permite repetir uma medição do benchmark.
//
// Referências:
//  - Enunciado do Projeto B, seções 4 (formatos) e 5 (gerador de instâncias).
//  - CLRS 3ª ed., seção 5.3 (permutação aleatória uniforme por Fisher-Yates).
// Implementação escrita com auxílio de IA (Claude, Anthropic); revisada pelo autor.
// Autor: Eduardo Bandeira

#ifndef GENERATOR_HPP
#define GENERATOR_HPP

#include <ostream>
#include <random>
#include <vector>

// relacoes.txt: friendships linhas "A x y AAAA-MM-DD" e follows linhas "S x y",
// misturadas em ordem aleatória, entre pares de alunos distintos sorteados de ids.
// Os seguimentos não se repetem: follows não pode exceder n * (n - 1).
// As datas caem em 2026 (dia de 1 a 28, válido em qualquer mês).
// Exige pelo menos 2 alunos se houver relação. Tempo esperado O(m), espaço O(follows).
void WriteRelations(std::ostream& out, const std::vector<int>& ids, long long friendships,
                    long long follows, std::mt19937& rng);

// eventos.txt: primeira linha k, depois k linhas "id inicio fim nome" com ids 0..k-1,
// início sorteado no dia (0 a 1439) e duração de 0 a 180 minutos, sem passar de 1440.
// Complexidade: Θ(k).
void WriteEvents(std::ostream& out, int k, std::mt19937& rng);

// rankings.txt: uma linha "id item ..." por aluno, com os itens item0..item(r-1)
// numa ordem aleatória diferente para cada aluno (Fisher-Yates), 10 <= r <= 1000.
// Complexidade: Θ(n·r).
void WriteRankings(std::ostream& out, const std::vector<int>& ids, int items, std::mt19937& rng);

#endif
