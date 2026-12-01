#include <iostream>
#include <stdexcept>
#include <string>

#include "actions.hpp"
#include "leitores.hpp"
#include "menu.hpp"

// Uso: CampusNet [pasta_dos_dados]   (padrão: data)
int main(int argc, char* argv[])
{
  std::string dataDir = argc > 1 ? argv[1] : "data";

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
        }
        catch (const std::runtime_error &erro)
        {
          std::cout << "Erro ao carregar dados: " << erro.what() << '\n';
        }
        break;
      case 4:
        RunCommunities(std::cin, std::cout, dataDir);
        break;
      case 5:
        RunInfluence(std::cin, std::cout, dataDir);
        break;
      case 7:
        RunSchedule(std::cout, dataDir);
        break;
      case 8:
        RunRankings(std::cin, std::cout, dataDir);
        break;
      default:
        std::cout << "RF" << opcao << " em desenvolvimento.\n";
    }
  }
}
