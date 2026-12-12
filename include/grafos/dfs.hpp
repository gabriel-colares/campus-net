#ifndef CAMPUSNET_DFS_HPP
#define CAMPUSNET_DFS_HPP

#include <vector>

#include "grafos/grafo.hpp"

struct ResultadoDfs
{
  // Quando existe um ciclo, a ordem fica vazia e o primeiro vértice do
  // ciclo é repetido no fim para representar o arco de fechamento.
  std::vector<int> ordem;
  std::vector<int> ciclo;
};

ResultadoDfs ordemTopologicaRecursiva(const Grafo &grade);
ResultadoDfs ordemTopologicaIterativa(const Grafo &grade);

struct PreRequisitosDisciplina
{
  // Um pré-requisito direto não aparece também na lista de indiretos.
  std::vector<int> diretos;
  std::vector<int> indiretos;
};

PreRequisitosDisciplina listarPreRequisitos(const Grafo &grade, int disciplina);

#endif
