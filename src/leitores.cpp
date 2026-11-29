#include "leitores.hpp"

#include "arquivo.hpp"
#include "indice.hpp"

DadosCampus carregarDados()
{
  DadosCampus dados;
  Indice<int> indices;
  lerAlunos(Arquivo("data/alunos.txt"), dados, indices);
  lerRelacoes(Arquivo("data/relacoes.txt"), dados, indices);
  lerGrade(Arquivo("data/grade.txt"), dados);
  lerEventos(Arquivo("data/eventos.txt"), dados);
  lerRankings(Arquivo("data/rankings.txt"), dados, indices);
  return dados;
}
