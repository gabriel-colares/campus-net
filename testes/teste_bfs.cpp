#include "grafos/bfs.hpp"

#include <cassert>
#include <sstream>
#include <string>
#include <vector>

#include "acoes/actions.hpp"

int main()
{
  Grafo amizades(7);
  const int arestas[][2] = {{0, 1}, {1, 2}, {2, 3}, {0, 4}, {4, 3}, {4, 5}};
  for (const auto &aresta : arestas)
  {
    amizades.adicionarArco(aresta[0], aresta[1]);
    amizades.adicionarArco(aresta[1], aresta[0]);
  }

  const auto resultado = buscaEmLargura(amizades, 0);
  assert((resultado.distancias == std::vector<int>{0, 1, 2, 2, 1, 2, -1}));
  assert((resultado.caminhoAte(3) == std::vector<int>{0, 4, 3}));
  assert((resultado.caminhoAte(0) == std::vector<int>{0}));
  assert(resultado.caminhoAte(6).empty());
  assert((resultado.alunosADistancia(2) == std::vector<int>{2, 3, 5}));
  assert(resultado.alunosADistancia(3).empty());
  assert(resultado.alunosADistancia(-1).empty());
  assert(buscaEmLargura(amizades, 6).alunosADistancia(1).empty());

  std::istringstream entrada("c 0 4\nd 0 2\nc 0 42\nd 42 1\nd 0 -1\nc 0 99\n\n");
  std::ostringstream saida;
  consultarSeparacao("dados", entrada, saida);
  const std::string texto = saida.str();
  assert(texto.find("Graus: 4\nCadeia: 0 -> 1 -> 2 -> 3 -> 4") != std::string::npos);
  assert(texto.find("Alunos a 2 grau(s) de 0: 2\n") != std::string::npos);
  assert(texto.find("Não há cadeia de amigos entre 0 e 42.") != std::string::npos);
  assert(texto.find("Nenhum aluno a 1 grau(s) de 42.") != std::string::npos);
  assert(texto.find("A distância deve ser maior ou igual a zero.") != std::string::npos);
  assert(texto.find("Aluno com ID 99 não encontrado.") != std::string::npos);
}
