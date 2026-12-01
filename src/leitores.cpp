#include "leitores.hpp"

#include "arquivo.hpp"
#include "indice.hpp"

DadosCampus carregarDados(const std::string &pasta)
{
  DadosCampus dados;
  Indice<int> indices;
  lerAlunos(Arquivo(pasta + "/alunos.txt"), dados, indices);
  lerRelacoes(Arquivo(pasta + "/relacoes.txt"), dados, indices);
  lerGrade(Arquivo(pasta + "/grade.txt"), dados);
  lerEventos(Arquivo(pasta + "/eventos.txt"), dados);
  lerRankings(Arquivo(pasta + "/rankings.txt"), dados, indices);
  return dados;
}
