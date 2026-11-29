#include "menu.hpp"

#include <iostream>
#include <string>

int menu()
{
  std::string linha;

  while (true)
  {
    std::cout << "\n1. Carregar dados do campus\n"
                 "2. Graus de separação\n"
                 "3. Grade de disciplinas\n"
                 "4. Comunidades dinâmicas\n"
                 "5. Top-K alunos mais influentes\n"
                 "6. Similaridade de perfis\n"
                 "7. Agenda máxima de eventos\n"
                 "8. Distância entre rankings\n"
                 "9. Executar benchmark\n"
                 "0. Sair\n"
                 "Opção: ";

    if (!std::getline(std::cin, linha))
    {
      std::cout << '\n';
      return 0;
    }

    if (linha.size() != 1 || linha[0] < '0' || linha[0] > '9')
    {
      std::cout << "Opção inválida. Digite um dígito de 0 a 9.\n";
      continue;
    }

    return linha[0] - '0';
  }
}
