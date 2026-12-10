#include <iostream>
#include <string>

#include "actions.hpp"
#include "benchmark.hpp"
#include "menu.hpp"

int main(int argc, char *argv[])
{
  const std::string pastaDados = argc > 1 ? argv[1] : "data";

  std::cout << "CampusNet - Rede Social Acadêmica\n";

  while (true)
  {
    const int opcao = menu();
    if (opcao == 1)
      consultarRede(std::cin, std::cout, pastaDados);
    else if (opcao == 2)
      consultarSeparacao(std::cin, std::cout, pastaDados);
    else if (opcao == 3)
      consultarGrade(std::cin, std::cout, pastaDados);
    else if (opcao == 4)
      RunCommunities(std::cin, std::cout, pastaDados);
    else if (opcao == 5)
      RunInfluence(std::cin, std::cout, pastaDados);
    else if (opcao == 6)
      consultarSimilaridade(std::cin, std::cout, pastaDados);
    else if (opcao == 7)
      RunSchedule(std::cout, pastaDados);
    else if (opcao == 8)
      RunRankings(std::cin, std::cout, pastaDados);
    else if (opcao == 9)
      RunBenchmark("benchmark.csv", std::cout);
    else if (opcao == 0)
      return 0;
  }
}
