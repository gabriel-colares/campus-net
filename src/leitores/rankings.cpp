#include "leitores/leitores.hpp"

#include <utility>

#include "leitores/arquivo.hpp"
#include "estruturas/indice.hpp"

// Cada ranking inserido tem um aluno cadastrado e itens únicos na ordem lida.
// Tempo esperado linear no arquivo; espaço auxiliar O(n + maior ranking).
void lerRankings(Arquivo arquivo, DadosCampus &dados, const Indice<int> &indices)
{
  std::vector<std::string> campos;
  std::vector<bool> temRanking(dados.alunos.size(), false);
  while (arquivo.proximaLinha(campos))
  {
    if (campos.empty())
    {
      continue;
    }
    if (campos.size() < 11 || campos.size() > 1001)
    {
      arquivo.erro("o ranking deve ter entre 10 e 1000 itens");
    }
    const int aluno = indices.buscar(arquivo.inteiro(campos[0]));
    if (aluno == -1 || temRanking[aluno])
    {
      arquivo.erro("ranking de aluno desconhecido ou repetido");
    }
    Indice<std::string> itens;
    for (std::size_t i = 1; i < campos.size(); ++i)
    {
      if (!itens.inserir(campos[i], 0))
      {
        arquivo.erro("item repetido no ranking: " + campos[i]);
      }
    }
    Ranking ranking;
    ranking.aluno = aluno;
    ranking.itens.assign(campos.begin() + 1, campos.end());
    dados.rankings.push_back(std::move(ranking));
    temRanking[aluno] = true;
  }
  if (dados.rankings.size() != dados.alunos.size())
  {
    arquivo.erro("faltam rankings de alunos cadastrados");
  }
}
