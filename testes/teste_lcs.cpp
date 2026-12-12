#include "algoritmos/lcs.hpp"

#include <cassert>
#include <sstream>
#include <string>
#include <vector>

#include "acoes/actions.hpp"

int main()
{
  const std::vector<std::string> a{"redes", "dados", "dados", "grafos"};
  const std::vector<std::string> b{"dados", "dados", "redes", "grafos"};
  const std::vector<std::string> comum{"dados", "dados", "grafos"};
  assert(comprimentoLcsRecursiva(a, b) == comum.size());
  assert(comprimentoLcsPd(a, b) == comum.size());
  assert(reconstruirLcs(a, b) == comum);
  assert(similaridadeLcs(comum.size(), a.size(), b.size()) == 0.75);

  const std::vector<std::string> palavra{"algoritmos"};
  const std::vector<std::string> outra{"algoritmo"};
  assert(comprimentoLcsRecursiva(palavra, outra) == 0);
  assert(comprimentoLcsPd(palavra, outra) == 0);
  assert(reconstruirLcs(palavra, outra).empty());
  assert(comprimentoLcsRecursiva({}, {}) == 0 && comprimentoLcsPd({}, {}) == 0);
  assert(comprimentoLcsRecursiva({}, b) == 0 && comprimentoLcsPd(a, {}) == 0);
  assert(reconstruirLcs({}, {}).empty() && reconstruirLcs(a, {}).empty());
  assert(similaridadeLcs(0, 0, 0) == 1.0);
  assert(similaridadeLcs(0, 0, b.size()) == 0.0);
  assert(similaridadeLcs(0, a.size(), 0) == 0.0);

  std::istringstream entrada("c 0 5\nt 0\nc 20 24\nc 20 42\nc 0 999\n\n");
  std::ostringstream saida;
  consultarSimilaridade("dados", entrada, saida);
  const std::string texto = saida.str();
  assert(texto.find("Subsequência comum (4 palavras): programacao grafos algoritmos pesquisa\n"
                    "Similaridade: 0.8\n") != std::string::npos);
  const auto primeiro = texto.find("  1. 5 (");
  const auto segundo = texto.find("  2. 7 (");
  const auto terceiro = texto.find("  3. 1 (");
  const auto quarto = texto.find("  4. 3 (");
  const auto quinto = texto.find("  5. 8 (");
  assert(primeiro < segundo && segundo < terceiro && terceiro < quarto && quarto < quinto);
  assert(quinto != std::string::npos && texto.find("  6. ") == std::string::npos);
  assert(texto.find("Subsequência comum (4 palavras): compiladores linguagens testes software\n"
                    "Similaridade: 1\n") != std::string::npos);
  assert(texto.find("Subsequência comum (0 palavras): nenhuma\n"
                    "Similaridade: 0\n") != std::string::npos);
  assert(texto.find("Aluno com ID 999 não encontrado.") != std::string::npos);
}
