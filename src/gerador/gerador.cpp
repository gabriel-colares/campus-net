#include <charconv>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>

#include "gerador/geracao.hpp"
#include "gerador/generator.hpp"

template <typename Inteiro>
static bool lerQuantidade(const std::string &texto, Inteiro &valor)
{
  const char *fim = texto.data() + texto.size();
  const auto resultado = std::from_chars(texto.data(), fim, valor);
  return resultado.ec == std::errc{} && resultado.ptr == fim && valor >= 0;
}

template <typename Escrita>
static void escreverArquivo(const std::filesystem::path &caminho, Escrita escrever)
{
  std::ofstream arquivo(caminho);
  if (!arquivo)
  {
    throw std::runtime_error("não foi possível criar " + caminho.string());
  }
  escrever(arquivo);
  arquivo.close();
  if (!arquivo)
  {
    throw std::runtime_error("falha ao gravar " + caminho.string());
  }
}

int main(int argc, char *argv[])
{
  if (argc != 10)
  {
    std::cerr << "Uso: gerador <pasta-nova> <semente> <alunos> <amizades> <seguimentos> "
                 "<disciplinas> <pre-requisitos> <eventos> <itens-ranking>\n";
    return 1;
  }

  unsigned semente;
  int alunos, disciplinas, preRequisitos, eventos, itensRanking;
  long long amizades, seguimentos;
  if (!lerQuantidade(argv[2], semente) || !lerQuantidade(argv[3], alunos) ||
      !lerQuantidade(argv[4], amizades) || !lerQuantidade(argv[5], seguimentos) ||
      !lerQuantidade(argv[6], disciplinas) || !lerQuantidade(argv[7], preRequisitos) ||
      !lerQuantidade(argv[8], eventos) || !lerQuantidade(argv[9], itensRanking))
  {
    std::cerr << "Erro: a semente e as quantidades devem ser inteiros não negativos dentro do limite do tipo.\n";
    return 1;
  }
  if ((alunos < 2 && (amizades != 0 || seguimentos != 0)) ||
      amizades > std::numeric_limits<long long>::max() - seguimentos)
  {
    std::cerr << "Erro: as relações exigem pelo menos dois alunos e uma soma de quantidades válida.\n";
    return 1;
  }
  if (seguimentos > static_cast<long long>(alunos) * (alunos - 1))
  {
    std::cerr << "Erro: a quantidade de seguimentos excede os pares distintos de alunos possíveis.\n";
    return 1;
  }
  const long long maximoPreRequisitos = static_cast<long long>(disciplinas) * (disciplinas - 1) / 2;
  if (preRequisitos > maximoPreRequisitos || itensRanking < 10 || itensRanking > 1000)
  {
    std::cerr << "Erro: os pré-requisitos devem caber nos pares possíveis da grade "
                 "e cada ranking deve ter de 10 a 1000 itens.\n";
    return 1;
  }

  const std::filesystem::path pasta = argv[1];
  const char *arquivos[] = {"alunos.txt", "relacoes.txt", "grade.txt", "eventos.txt", "rankings.txt"};
  std::error_code erroPasta;
  if (!std::filesystem::create_directory(pasta, erroPasta))
  {
    std::cerr << "Erro: não foi possível criar a pasta de saída " << pasta.string() << ": "
              << (erroPasta ? erroPasta.message() : "a pasta já existe") << '\n';
    return 1;
  }

  try
  {
    std::vector<int> ids(alunos);
    for (int i = 0; i < alunos; ++i)
    {
      ids[i] = i;
    }

    std::mt19937 gerador(semente);
    escreverArquivo(pasta / "alunos.txt", [&](std::ostream &saida)
                    { escreverAlunos(saida, ids, gerador); });
    escreverArquivo(pasta / "relacoes.txt", [&](std::ostream &saida)
                    { WriteRelations(saida, ids, amizades, seguimentos, gerador); });
    escreverArquivo(pasta / "grade.txt", [&](std::ostream &saida)
                    { escreverGrade(saida, disciplinas, preRequisitos, gerador); });
    escreverArquivo(pasta / "eventos.txt", [&](std::ostream &saida)
                    { WriteEvents(saida, eventos, gerador); });
    escreverArquivo(pasta / "rankings.txt", [&](std::ostream &saida)
                    { WriteRankings(saida, ids, itensRanking, gerador); });
  }
  catch (const std::exception &erro)
  {
    for (const char *arquivo : arquivos)
    {
      std::filesystem::remove(pasta / arquivo, erroPasta);
    }
    std::filesystem::remove(pasta, erroPasta);
    std::cerr << "Erro ao gerar instância: " << erro.what() << '\n';
    return 1;
  }

  std::cout << "Instância gerada em " << pasta.string() << " (semente " << semente << ").\n";
  return 0;
}
