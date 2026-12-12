#include "acoes/actions.hpp"

#include "acoes/comum.hpp"
#include "leitores/leitores.hpp"

void consultarRede(const std::string &pasta, std::istream &entrada, std::ostream &saida)
{
  DadosCampus dados;

  if (!LoadCampus(saida, pasta, dados, false))
    return;

  saida << "Dados carregados:\n"
        << dados.alunos.size() << " aluno(s), " << dados.amizades.size()
        << " amizade(s), " << dados.seguidores.size() << " relação(ões) de seguimento\n"
        << dados.disciplinas.size() << " disciplina(s), " << dados.preRequisitos.size()
        << " pré-requisito(s), " << dados.eventos.size() << " evento(s), "
        << dados.rankings.size() << " ranking(s)\n";

  if (dados.alunos.empty())
  {
    saida << "Não há alunos cadastrados para consultar.\n";
    return;
  }

  std::string linha;
  while (true)
  {
    saida << "ID do aluno para consultar os graus (Enter para voltar): ";
    if (!std::getline(entrada, linha) || linha.find_first_not_of(" \t\r") == std::string::npos)
      return;

    int id;
    if (!ParseOneInt(linha, id))
    {
      saida << "ID inválido. Digite um número inteiro.\n";
      continue;
    }

    const int indice = dados.indicesAlunos.buscar(id);
    if (indice == -1)
    {
      saida << "Aluno com ID " << id << " não encontrado.\n";
      continue;
    }

    const Aluno &aluno = dados.alunos[indice];
    saida << "Aluno " << aluno.id << " (" << aluno.nome << "):\n"
          << "  Grau de entrada (seguidores): " << dados.grafoSeguidores.grauEntrada(indice) << '\n'
          << "  Grau de saída (contas seguidas): " << dados.grafoSeguidores.grauSaida(indice) << '\n';
  }
}
