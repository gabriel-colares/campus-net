#include "acoes/actions.hpp"

#include <sstream>
#include <stdexcept>

#include "acoes/comum.hpp"
#include "grafos/dfs.hpp"
#include "leitores/leitores.hpp"

static void exibirCodigosDisciplinas(std::ostream &saida, const std::vector<Disciplina> &disciplinas,
                            const std::vector<int> &indices, const char *separador)
{
  if (indices.empty())
  {
    saida << "nenhum\n";
    return;
  }
  saida << disciplinas[indices.front()].codigo;
  for (std::size_t i = 1; i < indices.size(); ++i)
  {
    saida << separador << disciplinas[indices[i]].codigo;
  }
  saida << '\n';
}

void consultarGrade(const std::string &pasta, std::istream &entrada, std::ostream &saida)
{
  try
  {
    const DadosCampus dados = carregarDados(pasta);
    if (dados.disciplinas.empty())
    {
      saida << "A grade não tem disciplinas cadastradas.\n";
      return;
    }

    const auto resultado = ordemTopologicaIterativa(dados.grafoGrade);
    if (resultado.ciclo.empty())
    {
      saida << "Ordem topológica: ";
      exibirCodigosDisciplinas(saida, dados.disciplinas, resultado.ordem, " -> ");
    }
    else
    {
      saida << "Ciclo de pré-requisitos: ";
      exibirCodigosDisciplinas(saida, dados.disciplinas, resultado.ciclo, " -> ");
    }

    std::string linha;
    while (AskLine(entrada, saida, "Código da disciplina para consultar pré-requisitos "
                                   "(Enter para voltar): ", linha) &&
           linha.find_first_not_of(" \t") != std::string::npos)
    {
      std::istringstream consulta(linha);
      std::string codigo, extra;
      if (!(consulta >> codigo) || consulta >> extra)
      {
        saida << "Entrada inválida. Digite apenas o código da disciplina.\n";
        continue;
      }
      const int disciplina = dados.indicesDisciplinas.buscar(codigo);
      if (disciplina == -1)
      {
        saida << "Disciplina " << codigo << " não encontrada.\n";
        continue;
      }

      const auto requisitos = listarPreRequisitos(dados.grafoGrade, disciplina);
      saida << "Pré-requisitos diretos: ";
      exibirCodigosDisciplinas(saida, dados.disciplinas, requisitos.diretos, ", ");
      saida << "Pré-requisitos indiretos: ";
      exibirCodigosDisciplinas(saida, dados.disciplinas, requisitos.indiretos, ", ");
    }
  }
  catch (const std::runtime_error &erro)
  {
    saida << "Erro ao carregar dados: " << erro.what() << '\n';
  }
}
