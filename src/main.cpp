#include <iostream>
#include <string>

#include "acoes/actions.hpp"
#include "benchmark/benchmark.hpp"
#include "menu.hpp"

int main(int argc, char *argv[])
{
  const std::string pastaDados = argc > 1 ? argv[1] : "dados";

  std::cout << "CampusNet - Rede Social Acadêmica\n";

  while (true)
  {
    const int opcao = menu();
    if (opcao == 1)
      consultarRede(pastaDados);
    else if (opcao == 2)
      consultarSeparacao(pastaDados);
    else if (opcao == 3)
      consultarGrade(pastaDados);
    else if (opcao == 4)
      RunCommunities(pastaDados);
    else if (opcao == 5)
      RunInfluence(pastaDados);
    else if (opcao == 6)
      consultarSimilaridade(pastaDados);
    else if (opcao == 7)
      RunSchedule(pastaDados);
    else if (opcao == 8)
      RunRankings(pastaDados);
    else if (opcao == 9)
      RunBenchmark("benchmark.csv");
    else if (opcao == 0)
      return 0;
  }
}
