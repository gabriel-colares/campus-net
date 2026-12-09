#ifndef CAMPUSNET_GERACAO_HPP
#define CAMPUSNET_GERACAO_HPP

#include <ostream>
#include <random>
#include <string>
#include <vector>

// O prefixo identifica o vocabulário; prefixos distintos geram palavras disjuntas.
std::vector<std::string> gerarPerfil(int palavras, char prefixo, std::mt19937 &gerador);
void escreverAlunos(std::ostream &saida, const std::vector<int> &ids, std::mt19937 &gerador);

// Gera uma grade acíclica com pré-requisitos distintos, de menor para maior índice.
// A quantidade de pré-requisitos deve caber nos pares de disciplinas possíveis.
void escreverGrade(std::ostream &saida, int disciplinas, int preRequisitos, std::mt19937 &gerador);

#endif
