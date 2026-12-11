#include "leitores/leitores.hpp"

#include <cassert>
#include <vector>

int main()
{
  const DadosCampus dados = carregarDados();
  const int aluno0 = dados.indicesAlunos.buscar(0);
  const int aluno1 = dados.indicesAlunos.buscar(1);
  const int aluno2 = dados.indicesAlunos.buscar(2);
  const int aluno4 = dados.indicesAlunos.buscar(4);
  assert(aluno0 >= 0 && aluno1 >= 0 && aluno2 >= 0 && aluno4 >= 0);

  const Grafo &amizades = dados.grafoAmizades;
  assert(amizades.quantidadeVertices() == dados.alunos.size());
  assert(amizades.grauSaida(aluno0) == 1);
  assert(amizades.arco(amizades.primeiraSaida(aluno0)).destino == aluno1);
  assert(amizades.grauSaida(aluno1) == 2);

  const Grafo &seguidores = dados.grafoSeguidores;
  assert(seguidores.grauSaida(aluno0) == 2 && seguidores.grauEntrada(aluno0) == 0);
  assert(seguidores.grauSaida(aluno2) == 1 && seguidores.grauEntrada(aluno2) == 3);
  std::vector<bool> origens(dados.alunos.size(), false);
  for (auto i = seguidores.primeiraEntrada(aluno2); i != Grafo::semArco;)
  {
    const auto &arco = seguidores.arco(i);
    assert(arco.destino == aluno2);
    origens[arco.origem] = true;
    i = arco.proximaEntrada;
  }
  assert(origens[aluno0] && origens[aluno1] && origens[aluno4]);

  const int aed1 = dados.indicesDisciplinas.buscar("AED1");
  const int aed2 = dados.indicesDisciplinas.buscar("AED2");
  const int eda = dados.indicesDisciplinas.buscar("EDA");
  assert(aed1 >= 0 && aed2 >= 0 && eda >= 0);
  const Grafo &grade = dados.grafoGrade;
  assert(grade.quantidadeVertices() == dados.disciplinas.size());
  assert(grade.arco(grade.primeiraSaida(aed1)).destino == aed2);
  assert(grade.arco(grade.primeiraEntrada(eda)).origem == aed2);
  assert(grade.primeiraEntrada(aed1) == Grafo::semArco);
}
