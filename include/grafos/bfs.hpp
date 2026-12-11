#ifndef CAMPUSNET_BFS_HPP
#define CAMPUSNET_BFS_HPP

#include <vector>

#include "grafos/grafo.hpp"

struct ResultadoBfs
{
  // As posições são índices internos. Distância -1 indica vértice inalcançável.
  // A origem e os vértices inalcançáveis têm predecessor -1.
  std::vector<int> distancias;
  std::vector<int> predecessores;

  // Retorna o caminho da origem ao destino, ou vazio se não houver rota.
  std::vector<int> caminhoAte(int destino) const;
  std::vector<int> alunosADistancia(int distancia) const;
};

ResultadoBfs buscaEmLargura(const Grafo &grafo, int origem);

#endif
