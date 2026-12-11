#include "leitores/leitores.hpp"

#include "leitores/arquivo.hpp"

DadosCampus carregarDados(const std::string &pasta)
{
  DadosCampus dados;
  lerAlunos(Arquivo(pasta + "/alunos.txt"), dados, dados.indicesAlunos);
  lerRelacoes(Arquivo(pasta + "/relacoes.txt"), dados, dados.indicesAlunos);
  lerGrade(Arquivo(pasta + "/grade.txt"), dados);
  lerEventos(Arquivo(pasta + "/eventos.txt"), dados);
  lerRankings(Arquivo(pasta + "/rankings.txt"), dados, dados.indicesAlunos);

  dados.grafoAmizades = Grafo(dados.alunos.size());
  dados.grafoSeguidores = Grafo(dados.alunos.size());
  dados.grafoGrade = Grafo(dados.disciplinas.size());

  // Após cada iteração, o grafo representa exatamente os registros já
  // percorridos. A montagem dos três grafos custa O(V + E).
  for (const Amizade &amizade : dados.amizades)
  {
    dados.grafoAmizades.adicionarArco(amizade.aluno1, amizade.aluno2);
    dados.grafoAmizades.adicionarArco(amizade.aluno2, amizade.aluno1);
  }
  for (const Seguimento &seguimento : dados.seguidores)
  {
    dados.grafoSeguidores.adicionarArco(seguimento.seguidor, seguimento.seguido);
  }
  for (const PreRequisito &preRequisito : dados.preRequisitos)
  {
    dados.grafoGrade.adicionarArco(preRequisito.requisito, preRequisito.disciplina);
  }
  return dados;
}
