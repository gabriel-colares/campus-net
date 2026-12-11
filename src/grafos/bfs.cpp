#include "grafos/bfs.hpp"

// A fila contém os vértices descobertos e ainda não explorados em ordem
// não decrescente de distância. Cada vértice entra uma vez, ao ser descoberto.
// Tempo O(V + E) e espaço auxiliar O(V).
ResultadoBfs buscaEmLargura(const Grafo &grafo, int origem)
{
  const auto quantidade = grafo.quantidadeVertices();
  ResultadoBfs resultado{
      std::vector<int>(quantidade, -1),
      std::vector<int>(quantidade, -1),
  };

  std::vector<int> fila(quantidade);
  std::size_t inicio = 0;
  std::size_t fim = 0;
  resultado.distancias.at(origem) = 0;
  fila[fim++] = origem;

  while (inicio < fim)
  {
    const int atual = fila[inicio++];
    for (auto i = grafo.primeiraSaida(atual); i != Grafo::semArco;)
    {
      const auto &arco = grafo.arco(i);
      const int vizinho = arco.destino;
      if (resultado.distancias[vizinho] == -1)
      {
        resultado.distancias[vizinho] = resultado.distancias[atual] + 1;
        resultado.predecessores[vizinho] = atual;
        fila[fim++] = vizinho;
      }
      i = arco.proximaSaida;
    }
  }
  return resultado;
}

// Preenche o caminho do fim para o início, em O(d + 1) tempo e espaço.
std::vector<int> ResultadoBfs::caminhoAte(int destino) const
{
  const int distancia = distancias.at(destino);
  if (distancia == -1)
  {
    return {};
  }

  std::vector<int> caminho(static_cast<std::size_t>(distancia) + 1);
  for (auto posicao = caminho.size(); posicao != 0; --posicao)
  {
    caminho[posicao - 1] = destino;
    destino = predecessores[destino];
  }
  return caminho;
}

// Percorre as distâncias em O(V), preservando a ordem interna dos alunos.
std::vector<int> ResultadoBfs::alunosADistancia(int distancia) const
{
  std::vector<int> alunos;
  if (distancia < 0)
  {
    return alunos;
  }

  for (std::size_t aluno = 0; aluno < distancias.size(); ++aluno)
  {
    if (distancias[aluno] == distancia)
    {
      alunos.push_back(static_cast<int>(aluno));
    }
  }
  return alunos;
}
