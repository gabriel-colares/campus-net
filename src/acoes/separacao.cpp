#include "acoes/actions.hpp"

#include <sstream>
#include <stdexcept>

#include "grafos/bfs.hpp"
#include "acoes/comum.hpp"
#include "leitores/leitores.hpp"

void consultarSeparacao(const std::string &pasta, std::istream &entrada, std::ostream &saida)
{
  try
  {
    const DadosCampus dados = carregarDados(pasta);
    if (dados.alunos.empty())
    {
      saida << "Não há alunos cadastrados para consultar.\n";
      return;
    }

    std::string linha;
    while (AskLine(entrada, saida, "\n[c origem destino] Caminho; [d origem distância] Camada; "
                                   "Enter para voltar: ", linha) &&
           linha.find_first_not_of(" \t") != std::string::npos)
    {
      std::istringstream consulta(linha);
      std::string comando, extra;
      int idOrigem, argumento;
      if (!(consulta >> comando >> idOrigem >> argumento) || consulta >> extra ||
          (comando != "c" && comando != "d"))
      {
        saida << "Entrada inválida. Use: c origem destino ou d origem distância.\n";
        continue;
      }

      const int origem = dados.indicesAlunos.buscar(idOrigem);
      if (origem == -1)
      {
        saida << "Aluno com ID " << idOrigem << " não encontrado.\n";
        continue;
      }

      if (comando == "c")
      {
        const int destino = dados.indicesAlunos.buscar(argumento);
        if (destino == -1)
        {
          saida << "Aluno com ID " << argumento << " não encontrado.\n";
          continue;
        }

        const auto resultado = buscaEmLargura(dados.grafoAmizades, origem);
        const auto caminho = resultado.caminhoAte(destino);
        if (caminho.empty())
        {
          saida << "Não há cadeia de amigos entre " << idOrigem << " e " << argumento << ".\n";
          continue;
        }

        saida << "Graus: " << resultado.distancias[destino] << "\nCadeia: " << idOrigem;
        for (std::size_t i = 1; i < caminho.size(); ++i)
        {
          saida << " -> " << dados.alunos[caminho[i]].id;
        }
        saida << '\n';
      }
      else
      {
        if (argumento < 0)
        {
          saida << "A distância deve ser maior ou igual a zero.\n";
          continue;
        }

        const auto resultado = buscaEmLargura(dados.grafoAmizades, origem);
        const auto camada = resultado.alunosADistancia(argumento);
        if (camada.empty())
        {
          saida << "Nenhum aluno a " << argumento << " grau(s) de " << idOrigem << ".\n";
          continue;
        }

        saida << "Alunos a " << argumento << " grau(s) de " << idOrigem << ':';
        for (const int aluno : camada)
        {
          saida << ' ' << dados.alunos[aluno].id;
        }
        saida << '\n';
      }
    }
  }
  catch (const std::runtime_error &erro)
  {
    saida << "Erro ao carregar dados: " << erro.what() << '\n';
  }
}
