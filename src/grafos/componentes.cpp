#include "grafos/componentes.hpp"

// A pilha contém vértices já rotulados cujas listas ainda serão exploradas.
// Marcar na inserção garante que cada vértice entre na pilha uma única vez.
// Tempo O(V + E) e espaço auxiliar O(V).
std::vector<int> componentesAmizades(const Grafo &amizades)
{
  const int quantidade = static_cast<int>(amizades.quantidadeVertices());
  std::vector<int> rotulos(quantidade, -1);
  std::vector<int> pilha(quantidade);
  std::size_t topo = 0;

  for (int raiz = 0; raiz < quantidade; ++raiz)
  {
    if (rotulos[raiz] != -1)
    {
      continue;
    }
    rotulos[raiz] = raiz;
    pilha[topo++] = raiz;

    while (topo != 0)
    {
      const int vertice = pilha[--topo];
      for (auto i = amizades.primeiraSaida(vertice); i != Grafo::semArco;)
      {
        const auto &arco = amizades.arco(i);
        const int vizinho = arco.destino;
        if (rotulos[vizinho] == -1)
        {
          rotulos[vizinho] = raiz;
          pilha[topo++] = vizinho;
        }
        i = arco.proximaSaida;
      }
    }
  }
  return rotulos;
}
