#include "grafos/dfs.hpp"

#include <algorithm>
#include <utility>

namespace
{
enum class Cor
{
  branca,
  cinza,
  preta
};

struct EstadoDfs
{
  explicit EstadoDfs(std::size_t quantidade) : cores(quantidade, Cor::branca), pais(quantidade, -1)
  {
  }

  std::vector<Cor> cores;
  std::vector<int> pais;
  ResultadoDfs resultado;
};

void registrarCiclo(EstadoDfs &estado, int atual, int ancestral)
{
  auto &ciclo = estado.resultado.ciclo;
  for (int vertice = atual; vertice != ancestral; vertice = estado.pais[vertice])
  {
    ciclo.push_back(vertice);
  }
  ciclo.push_back(ancestral);
  std::reverse(ciclo.begin(), ciclo.end());
  ciclo.push_back(ancestral);
  estado.resultado.ordem.clear();
}

// Os vértices cinza formam o caminho ativo da DFS. Os pretos já tiveram
// todos os arcos examinados e foram registrados na ordem de término.
bool visitarRecursivamente(const Grafo &grade, int atual, EstadoDfs &estado)
{
  estado.cores[atual] = Cor::cinza;
  for (auto i = grade.primeiraSaida(atual); i != Grafo::semArco;)
  {
    const auto &arco = grade.arco(i);
    const int vizinho = arco.destino;
    if (estado.cores[vizinho] == Cor::cinza)
    {
      registrarCiclo(estado, atual, vizinho);
      return false;
    }
    if (estado.cores[vizinho] == Cor::branca)
    {
      estado.pais[vizinho] = atual;
      if (!visitarRecursivamente(grade, vizinho, estado))
      {
        return false;
      }
    }
    i = arco.proximaSaida;
  }
  estado.cores[atual] = Cor::preta;
  estado.resultado.ordem.push_back(atual);
  return true;
}

struct QuadroDfs
{
  int vertice;
  std::size_t proximoArco;
};

enum class TipoRequisito
{
  nenhum,
  propriaDisciplina,
  direto,
  indireto
};
}

// Cada vértice e cada arco são examinados no máximo uma vez. Tempo O(V + E)
// e espaço auxiliar O(V), incluindo a pilha de chamadas.
ResultadoDfs ordemTopologicaRecursiva(const Grafo &grade)
{
  const int quantidade = static_cast<int>(grade.quantidadeVertices());
  EstadoDfs estado(quantidade);
  for (int raiz = 0; raiz < quantidade; ++raiz)
  {
    if (estado.cores[raiz] == Cor::branca && !visitarRecursivamente(grade, raiz, estado))
    {
      return std::move(estado.resultado);
    }
  }
  std::reverse(estado.resultado.ordem.begin(), estado.resultado.ordem.end());
  return std::move(estado.resultado);
}

// Cada quadro substitui uma chamada recursiva: guarda o vértice cinza e
// o próximo arco a examinar quando o filho terminar. Tempo O(V + E) e espaço O(V).
ResultadoDfs ordemTopologicaIterativa(const Grafo &grade)
{
  const int quantidade = static_cast<int>(grade.quantidadeVertices());
  EstadoDfs estado(quantidade);
  std::vector<QuadroDfs> pilha(quantidade);
  std::size_t topo = 0;
  for (int raiz = 0; raiz < quantidade; ++raiz)
  {
    if (estado.cores[raiz] != Cor::branca)
    {
      continue;
    }
    estado.cores[raiz] = Cor::cinza;
    pilha[topo++] = {raiz, grade.primeiraSaida(raiz)};

    while (topo != 0)
    {
      QuadroDfs &quadro = pilha[topo - 1];
      const int atual = quadro.vertice;
      if (quadro.proximoArco == Grafo::semArco)
      {
        estado.cores[atual] = Cor::preta;
        estado.resultado.ordem.push_back(atual);
        --topo;
        continue;
      }

      const auto &arco = grade.arco(quadro.proximoArco);
      quadro.proximoArco = arco.proximaSaida;
      const int vizinho = arco.destino;
      if (estado.cores[vizinho] == Cor::cinza)
      {
        registrarCiclo(estado, atual, vizinho);
        return std::move(estado.resultado);
      }
      if (estado.cores[vizinho] == Cor::branca)
      {
        estado.cores[vizinho] = Cor::cinza;
        estado.pais[vizinho] = atual;
        pilha[topo++] = {vizinho, grade.primeiraSaida(vizinho)};
      }
    }
  }
  std::reverse(estado.resultado.ordem.begin(), estado.resultado.ordem.end());
  return std::move(estado.resultado);
}

// Marca primeiro os requisitos diretos. Cada item da pilha já foi marcado
// e terá suas entradas exploradas uma vez. Tempo O(V + E), espaço O(V).
PreRequisitosDisciplina listarPreRequisitos(const Grafo &grade, int disciplina)
{
  const int quantidade = static_cast<int>(grade.quantidadeVertices());
  std::vector<TipoRequisito> tipos(quantidade, TipoRequisito::nenhum);
  tipos.at(disciplina) = TipoRequisito::propriaDisciplina;
  std::vector<int> pilha(quantidade);
  std::size_t topo = 0;
  for (auto i = grade.primeiraEntrada(disciplina); i != Grafo::semArco;)
  {
    const auto &arco = grade.arco(i);
    if (tipos[arco.origem] == TipoRequisito::nenhum)
    {
      tipos[arco.origem] = TipoRequisito::direto;
      pilha[topo++] = arco.origem;
    }
    i = arco.proximaEntrada;
  }

  while (topo != 0)
  {
    const int atual = pilha[--topo];
    for (auto i = grade.primeiraEntrada(atual); i != Grafo::semArco;)
    {
      const auto &arco = grade.arco(i);
      if (tipos[arco.origem] == TipoRequisito::nenhum)
      {
        tipos[arco.origem] = TipoRequisito::indireto;
        pilha[topo++] = arco.origem;
      }
      i = arco.proximaEntrada;
    }
  }

  PreRequisitosDisciplina resultado;
  for (int vertice = 0; vertice < quantidade; ++vertice)
  {
    if (tipos[vertice] == TipoRequisito::direto)
    {
      resultado.diretos.push_back(vertice);
    }
    else if (tipos[vertice] == TipoRequisito::indireto)
    {
      resultado.indiretos.push_back(vertice);
    }
  }
  return resultado;
}
