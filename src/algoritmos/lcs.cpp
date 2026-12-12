#include "algoritmos/lcs.hpp"

#include <algorithm>

namespace
{
using TabelaLcs = std::vector<std::vector<std::size_t>>;

// LCS dos prefixos de tamanhos i e j, sem reutilizar resultados.
// Pior caso O(2^(i+j)) em comparações e O(i+j) de pilha.
std::size_t comprimentoRecursivo(const std::vector<std::string> &a, const std::vector<std::string> &b, std::size_t i, std::size_t j)
{
  if (i == 0 || j == 0)
  {
    return 0;
  }
  if (a[i - 1] == b[j - 1])
  {
    return 1 + comprimentoRecursivo(a, b, i - 1, j - 1);
  }
  return std::max(comprimentoRecursivo(a, b, i - 1, j), comprimentoRecursivo(a, b, i, j - 1));
}

// Antes de preencher (i,j), a linha anterior e as células à esquerda já
// guardam a LCS dos prefixos correspondentes. Tempo e espaço O((m+1)(n+1)).
TabelaLcs montarTabela(const std::vector<std::string> &a, const std::vector<std::string> &b)
{
  TabelaLcs tabela(a.size() + 1, std::vector<std::size_t>(b.size() + 1, 0));
  for (std::size_t i = 1; i <= a.size(); ++i)
  {
    for (std::size_t j = 1; j <= b.size(); ++j)
    {
      if (a[i - 1] == b[j - 1])
      {
        tabela[i][j] = 1 + tabela[i - 1][j - 1];
      }
      else
      {
        tabela[i][j] = std::max(tabela[i - 1][j], tabela[i][j - 1]);
      }
    }
  }
  return tabela;
}
}

std::size_t comprimentoLcsRecursiva(const std::vector<std::string> &a, const std::vector<std::string> &b)
{
  return comprimentoRecursivo(a, b, a.size(), b.size());
}

std::size_t comprimentoLcsPd(const std::vector<std::string> &a, const std::vector<std::string> &b)
{
  return montarTabela(a, b).back().back();
}

std::vector<std::string> reconstruirLcs(const std::vector<std::string> &a, const std::vector<std::string> &b)
{
  const auto tabela = montarTabela(a, b);
  std::vector<std::string> subsequencia(tabela.back().back());
  std::size_t i = a.size(), j = b.size(), posicao = subsequencia.size();
  // O sufixo já preenchido permanece válido; a célula atual indica o
  // comprimento que ainda falta reconstruir. São O(m+n) passos após a tabela.
  while (posicao != 0)
  {
    if (a[i - 1] == b[j - 1])
    {
      subsequencia[--posicao] = a[i - 1];
      --i;
      --j;
    }
    else if (tabela[i - 1][j] >= tabela[i][j - 1])
    {
      --i;
    }
    else
    {
      --j;
    }
  }
  return subsequencia;
}

double similaridadeLcs(std::size_t comprimento, std::size_t tamanhoA, std::size_t tamanhoB)
{
  if (tamanhoA == 0 && tamanhoB == 0)
  {
    return 1.0;
  }
  return 2.0 * comprimento / (static_cast<double>(tamanhoA) + tamanhoB);
}
