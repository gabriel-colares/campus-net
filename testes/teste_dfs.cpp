#include "grafos/dfs.hpp"

#include <cassert>
#include <sstream>
#include <string>
#include <vector>

#include "acoes/actions.hpp"
#include "leitores/leitores.hpp"

int main()
{
  Grafo grade(6);
  const int ligacoes[][2] = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {1, 4}, {1, 4}};
  for (const auto &ligacao : ligacoes)
  {
    grade.adicionarArco(ligacao[0], ligacao[1]);
  }

  const auto recursiva = ordemTopologicaRecursiva(grade);
  const auto iterativa = ordemTopologicaIterativa(grade);
  assert(recursiva.ciclo.empty() && iterativa.ciclo.empty());
  assert(recursiva.ordem == iterativa.ordem && iterativa.ordem.size() == 6);
  std::vector<int> posicoes(6, -1);
  for (std::size_t i = 0; i < iterativa.ordem.size(); ++i)
  {
    const int disciplina = iterativa.ordem[i];
    assert(disciplina >= 0 && disciplina < 6 && posicoes[disciplina] == -1);
    posicoes[disciplina] = static_cast<int>(i);
  }
  for (const auto &ligacao : ligacoes)
  {
    assert(posicoes[ligacao[0]] < posicoes[ligacao[1]]);
  }

  const auto requisitos = listarPreRequisitos(grade, 4);
  assert((requisitos.diretos == std::vector<int>{1, 3}));
  assert((requisitos.indiretos == std::vector<int>{0, 2}));
  const auto semRequisitos = listarPreRequisitos(grade, 5);
  assert(semRequisitos.diretos.empty() && semRequisitos.indiretos.empty());

  // Um vértice termina antes da DFS encontrar o ciclo, mas não sobra ordem parcial.
  Grafo circular(4);
  circular.adicionarArco(1, 2);
  circular.adicionarArco(2, 3);
  circular.adicionarArco(3, 1);
  const auto cicloRecursivo = ordemTopologicaRecursiva(circular);
  const auto cicloIterativo = ordemTopologicaIterativa(circular);
  assert(cicloRecursivo.ordem.empty() && cicloIterativo.ordem.empty());
  assert(cicloRecursivo.ciclo == cicloIterativo.ciclo);
  assert((cicloIterativo.ciclo == std::vector<int>{1, 2, 3, 1}));
  const auto requisitosCirculares = listarPreRequisitos(circular, 1);
  assert((requisitosCirculares.diretos == std::vector<int>{3}));
  assert((requisitosCirculares.indiretos == std::vector<int>{2}));

  Grafo autorreferencia(1);
  autorreferencia.adicionarArco(0, 0);
  const auto cicloProprio = ordemTopologicaIterativa(autorreferencia);
  assert(cicloProprio.ordem.empty() && (cicloProprio.ciclo == std::vector<int>{0, 0}));
  assert(ordemTopologicaRecursiva(autorreferencia).ciclo == cicloProprio.ciclo);

  const auto vaziaRecursiva = ordemTopologicaRecursiva(Grafo());
  const auto vaziaIterativa = ordemTopologicaIterativa(Grafo());
  assert(vaziaRecursiva.ordem.empty() && vaziaRecursiva.ciclo.empty());
  assert(vaziaIterativa.ordem.empty() && vaziaIterativa.ciclo.empty());

  const auto campus = carregarDados();
  const auto ordem = ordemTopologicaIterativa(campus.grafoGrade);
  assert(campus.disciplinas.size() == 46 && campus.preRequisitos.size() == 44);
  assert(ordem.ciclo.empty() && ordem.ordem.size() == campus.disciplinas.size());
  assert(ordem.ordem == ordemTopologicaRecursiva(campus.grafoGrade).ordem);
  std::vector<int> posicoesCampus(campus.disciplinas.size(), -1);
  for (std::size_t i = 0; i < ordem.ordem.size(); ++i)
  {
    const int disciplina = ordem.ordem[i];
    assert(disciplina >= 0 && disciplina < 46 && posicoesCampus[disciplina] == -1);
    posicoesCampus[disciplina] = static_cast<int>(i);
  }
  for (const auto &ligacao : campus.preRequisitos)
  {
    assert(posicoesCampus[ligacao.requisito] < posicoesCampus[ligacao.disciplina]);
  }

  std::istringstream entrada("PAA\nTCC\nATP\nINEXISTENTE\n\n");
  std::ostringstream saida;
  consultarGrade("dados", entrada, saida);
  const std::string texto = saida.str();
  assert(texto.find("Ordem topológica: ") != std::string::npos);
  assert(texto.find("Pré-requisitos diretos: CDVV, TG\n"
                    "Pré-requisitos indiretos: ATP, CDI, MD, EDB, EDA\n") != std::string::npos);
  assert(texto.find("Pré-requisitos diretos: IARN, PTAB, DAW, MPC\n"
                    "Pré-requisitos indiretos: ATP, PE, PAD, EDB, FMPB, ES, EDA\n") != std::string::npos);
  assert(texto.find("Pré-requisitos diretos: nenhum\n"
                    "Pré-requisitos indiretos: nenhum\n") != std::string::npos);
  assert(texto.find("Disciplina INEXISTENTE não encontrada.") != std::string::npos);
}
