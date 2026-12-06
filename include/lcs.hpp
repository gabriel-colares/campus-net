#ifndef CAMPUSNET_LCS_HPP
#define CAMPUSNET_LCS_HPP

#include <cstddef>
#include <string>
#include <vector>

std::size_t comprimentoLcsRecursiva(const std::vector<std::string> &a, const std::vector<std::string> &b);
std::size_t comprimentoLcsPd(const std::vector<std::string> &a, const std::vector<std::string> &b);
std::vector<std::string> reconstruirLcs(const std::vector<std::string> &a, const std::vector<std::string> &b);

// Usa 2 * comprimento / (tamanhoA + tamanhoB). Dois perfis vazios têm
// similaridade 1 por convenção; um perfil vazio e outro não vazio têm 0.
double similaridadeLcs(std::size_t comprimento, std::size_t tamanhoA, std::size_t tamanhoB);

#endif
