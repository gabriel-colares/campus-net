#include "grafos/grafo.hpp"

Grafo::Grafo(std::size_t quantidade) : vertices(quantidade)
{
}

// Cada arco pertence à lista de saída da origem e à de entrada do destino.
// Inserção no início das duas listas em O(1) amortizado; espaço total O(V + E).
void Grafo::adicionarArco(int origem, int destino)
{
  Lista &saidas = vertices.at(origem).saidas;
  Lista &entradas = vertices.at(destino).entradas;
  const std::size_t indice = arcos.size();
  arcos.push_back({origem, destino, saidas.primeiro, entradas.primeiro});
  saidas.primeiro = indice;
  entradas.primeiro = indice;
  ++saidas.grau;
  ++entradas.grau;
}

std::size_t Grafo::quantidadeVertices() const
{
  return vertices.size();
}

std::size_t Grafo::primeiraSaida(int vertice) const
{
  return vertices.at(vertice).saidas.primeiro;
}

std::size_t Grafo::primeiraEntrada(int vertice) const
{
  return vertices.at(vertice).entradas.primeiro;
}

const Grafo::Arco &Grafo::arco(std::size_t indice) const
{
  return arcos.at(indice);
}

std::size_t Grafo::grauSaida(int vertice) const
{
  return vertices.at(vertice).saidas.grau;
}

std::size_t Grafo::grauEntrada(int vertice) const
{
  return vertices.at(vertice).entradas.grau;
}
