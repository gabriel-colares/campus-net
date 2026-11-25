#include <iostream>

#include "menu.hpp"

int main()
{
  std::cout << "CampusNet - Rede Social Acadêmica\n";

  while (true)
  {
    int opcao = menu();
    if (opcao == 0)
    {
      return 0;
    }

    std::cout << "RF" << opcao << " em desenvolvimento.\n";
  }
}
