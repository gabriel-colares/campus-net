#include "leitores/leitores.hpp"

#include <utility>

#include "leitores/arquivo.hpp"

// Ao ler as ligações, todas as disciplinas já estão cadastradas.
// Tempo esperado linear no arquivo; o índice de códigos usa O(d) espaço.
void lerGrade(Arquivo arquivo, DadosCampus &dados)
{
  const std::vector<std::string> cabecalho = arquivo.registro(2);
  const int disciplinas = arquivo.quantidade(cabecalho[0]);
  const int preRequisitos = arquivo.quantidade(cabecalho[1]);

  for (int i = 0; i < disciplinas; ++i)
  {
    const std::vector<std::string> campos = arquivo.registro(2);
    if (!dados.indicesDisciplinas.inserir(campos[0], i))
    {
      arquivo.erro("código de disciplina repetido: " + campos[0]);
    }
    Disciplina disciplina;
    disciplina.codigo = campos[0];
    disciplina.nome = campos[1];
    dados.disciplinas.push_back(std::move(disciplina));
  }
  for (int i = 0; i < preRequisitos; ++i)
  {
    const std::vector<std::string> campos = arquivo.registro(2);
    PreRequisito preRequisito;
    preRequisito.requisito = dados.indicesDisciplinas.buscar(campos[0]);
    preRequisito.disciplina = dados.indicesDisciplinas.buscar(campos[1]);
    if (preRequisito.requisito == -1 || preRequisito.disciplina == -1)
    {
      arquivo.erro("pré-requisito referencia disciplina não cadastrada");
    }
    dados.preRequisitos.push_back(preRequisito);
  }
  arquivo.exigirFim();
}
