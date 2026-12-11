#ifndef CAMPUSNET_GRAFO_HPP
#define CAMPUSNET_GRAFO_HPP

#include <cstddef>
#include <limits>
#include <vector>

class Grafo
{
public:
  static constexpr std::size_t semArco = std::numeric_limits<std::size_t>::max();

  struct Arco
  {
    int origem;
    int destino;
    std::size_t proximaSaida;
    std::size_t proximaEntrada;
  };

  explicit Grafo(std::size_t quantidade = 0);

  void adicionarArco(int origem, int destino);

  std::size_t quantidadeVertices() const;
  std::size_t primeiraSaida(int vertice) const;
  std::size_t primeiraEntrada(int vertice) const;
  const Arco &arco(std::size_t indice) const;
  std::size_t grauSaida(int vertice) const;
  std::size_t grauEntrada(int vertice) const;

private:
  struct Lista
  {
    std::size_t primeiro = semArco;
    std::size_t grau = 0;
  };

  struct Vertice
  {
    Lista saidas;
    Lista entradas;
  };

  std::vector<Vertice> vertices;
  std::vector<Arco> arcos;
};

#endif
