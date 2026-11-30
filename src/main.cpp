#include <iostream>
#include <string>

#include "actions.hpp"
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
