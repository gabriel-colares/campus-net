#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "actions.hpp"
#include "benchmark.hpp"
#include "leitores.hpp"
#include "menu.hpp"

#ifdef _WIN32
// Só para o terminal do Windows mostrar acentos (ver main).
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX  // o g++ do MinGW já define
#define NOMINMAX
#endif
#include <windows.h>
#endif

static void consultarGraus(const DadosCampus &dados)
{
  if (dados.alunos.empty())
  {
    std::cout << "Não há alunos cadastrados para consultar.\n";
    return;
  }

  std::string linha;
  while (true)
  {
    std::cout << "ID do aluno para consultar os graus (Enter para voltar): ";
    if (!std::getline(std::cin, linha) || linha.find_first_not_of(" \t\r") == std::string::npos)
    {
      return;
    }

    std::istringstream entrada(linha);
    int id;
    std::string extra;
    if (!(entrada >> id) || entrada >> extra)
    {
      std::cout << "ID inválido. Digite um número inteiro.\n";
      continue;
    }

    const int indice = dados.indicesAlunos.buscar(id);
    if (indice == -1)
    {
      std::cout << "Aluno com ID " << id << " não encontrado.\n";
      continue;
    }

    const Aluno &aluno = dados.alunos[indice];
    std::cout << "Aluno " << aluno.id << " (" << aluno.nome << "):\n"
              << "  Grau de entrada (seguidores): " << dados.grafoSeguidores.grauEntrada(indice) << '\n'
              << "  Grau de saída (contas seguidas): " << dados.grafoSeguidores.grauSaida(indice) << '\n';
  }
}

// Uso: CampusNet [pasta_dos_dados]   (padrão: data)
int main(int argc, char* argv[])
{
  std::string dataDir = argc > 1 ? argv[1] : "data";

#ifdef _WIN32
  // Os textos e os nomes em alunos.txt estão em UTF-8; sem isto o terminal do
  // Windows mostra "Acad├¬mica" em vez de "Acadêmica".
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);
#endif

  std::cout << "CampusNet - Rede Social Acadêmica\n";

  while (true)
  {
    int opcao = menu();
    switch (opcao)
    {
      case 0:
        return 0;
      case 1:
        try
        {
          const DadosCampus dados = carregarDados(dataDir);
          std::cout << "Dados carregados:\n"
                    << dados.alunos.size() << " aluno(s), " << dados.amizades.size()
                    << " amizade(s), " << dados.seguidores.size() << " relação(ões) de seguimento\n"
                    << dados.disciplinas.size() << " disciplina(s), " << dados.preRequisitos.size()
                    << " pré-requisito(s), " << dados.eventos.size() << " evento(s), "
                    << dados.rankings.size() << " ranking(s)\n";
          consultarGraus(dados);
        }
        catch (const std::runtime_error &erro)
        {
          std::cout << "Erro ao carregar dados: " << erro.what() << '\n';
        }
        break;
      case 2:
        consultarSeparacao(std::cin, std::cout, dataDir);
        break;
      case 3:
        consultarGrade(std::cin, std::cout, dataDir);
        break;
      case 4:
        RunCommunities(std::cin, std::cout, dataDir);
        break;
      case 5:
        RunInfluence(std::cin, std::cout, dataDir);
        break;
      case 6:
        consultarSimilaridade(std::cin, std::cout, dataDir);
        break;
      case 7:
        RunSchedule(std::cout, dataDir);
        break;
      case 8:
        RunRankings(std::cin, std::cout, dataDir);
        break;
      case 9:
        // RF9: E1, E2 e E4 (Eduardo); o E3 (LCS) entra depois em RunBenchmark
        RunBenchmark("benchmark.csv", std::cout);
        break;
      default:
        std::cout << "RF" << opcao << " em desenvolvimento.\n";
    }
  }
}
