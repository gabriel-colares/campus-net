#include "gerador/geracao.hpp"

#include "estruturas/indice.hpp"

// Cada palavra é sorteada no mesmo vocabulário. Tempo e espaço O(palavras).
std::vector<std::string> gerarPerfil(int palavras, char prefixo, std::mt19937 &gerador)
{
  std::uniform_int_distribution<int> termo(10, 99);
  std::vector<std::string> perfil;
  perfil.reserve(palavras);
  for (int i = 0; i < palavras; ++i)
  {
    perfil.push_back(prefixo + std::to_string(termo(gerador)));
  }
  return perfil;
}

// Primeiro escreve todos os cadastros e depois um perfil para cada ID.
// Cada perfil tem tamanho limitado; tempo O(n) e espaço auxiliar O(1).
void escreverAlunos(std::ostream &saida, const std::vector<int> &ids, std::mt19937 &gerador)
{
  const char *cursos[] = {"Computacao", "Matematica", "Fisica", "Engenharia"};
  std::uniform_int_distribution<int> curso(0, 3), periodo(1, 8), palavras(3, 8);
  saida << ids.size() << '\n';
  for (int id : ids)
  {
    saida << id << " Aluno_" << id << ' ' << cursos[curso(gerador)] << ' ' << periodo(gerador) << '\n';
  }
  for (int id : ids)
  {
    saida << id;
    for (const std::string &palavra : gerarPerfil(palavras(gerador), 'p', gerador))
    {
      saida << ' ' << palavra;
    }
    saida << '\n';
  }
}

static long long paresAnteriores(int disciplina)
{
  return static_cast<long long>(disciplina) * (disciplina - 1) / 2;
}

// Os pares que terminam na disciplina j ocupam [j*(j-1)/2, j*(j+1)/2).
// A busca mantém o início do intervalo procurado entre inicio e fim.
static void escreverPreRequisito(std::ostream &saida, int disciplinas, long long par)
{
  int inicio = 1, fim = disciplinas;
  while (fim - inicio > 1)
  {
    const int meio = inicio + (fim - inicio) / 2;
    if (paresAnteriores(meio) <= par)
    {
      inicio = meio;
    }
    else
    {
      fim = meio;
    }
  }
  saida << 'D' << par - paresAnteriores(inicio) << " D" << inicio << '\n';
}

// Amostragem de Floyd: antes de cada sorteio, os pares escolhidos são
// distintos e menores que o limite atual. Tempo esperado O(d + p log d)
// e espaço O(p), sem enumerar todos os pares possíveis.
void escreverGrade(std::ostream &saida, int disciplinas, int preRequisitos, std::mt19937 &gerador)
{
  saida << disciplinas << ' ' << preRequisitos << '\n';
  for (int i = 0; i < disciplinas; ++i)
  {
    saida << 'D' << i << " Disciplina_" << i << '\n';
  }

  const long long totalPares = paresAnteriores(disciplinas);
  Indice<long long> escolhidos;
  for (long long limite = totalPares - preRequisitos; limite < totalPares; ++limite)
  {
    std::uniform_int_distribution<long long> sorteio(0, limite);
    const long long candidato = sorteio(gerador);
    const long long par = escolhidos.buscar(candidato) == -1 ? candidato : limite;
    escolhidos.inserir(par, 0);
    escreverPreRequisito(saida, disciplinas, par);
  }
}
