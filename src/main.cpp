#include <iostream>
#include <stdexcept>

#include "leitores.hpp"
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

    if (opcao != 1)
    {
      std::cout << "RF" << opcao << " em desenvolvimento.\n";
      continue;
    }

    try
    {
      const DadosCampus dados = carregarDados();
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
  }
}
