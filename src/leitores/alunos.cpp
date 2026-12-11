#include "leitores/leitores.hpp"

#include <utility>

#include "leitores/arquivo.hpp"
#include "estruturas/indice.hpp"

// Cada cadastro tem um índice único e cada perfil preenche esse índice uma vez.
// Tempo esperado linear no arquivo; espaço auxiliar O(n).
void lerAlunos(Arquivo arquivo, DadosCampus &dados, Indice<int> &indices)
{
  const int quantidade = arquivo.quantidade(arquivo.registro(1)[0]);
  for (int i = 0; i < quantidade; ++i)
  {
    const std::vector<std::string> campos = arquivo.registro(4);
    const int id = arquivo.inteiro(campos[0]);
    const int periodo = arquivo.inteiro(campos[3]);
    if (periodo < 1)
    {
      arquivo.erro("o período deve ser positivo");
    }
    if (!indices.inserir(id, i))
    {
      arquivo.erro("ID de aluno repetido: " + campos[0]);
    }
    Aluno aluno;
    aluno.id = id;
    aluno.nome = campos[1];
    aluno.curso = campos[2];
    aluno.periodo = periodo;
    dados.alunos.push_back(std::move(aluno));
  }

  std::vector<bool> temPerfil(quantidade, false);
  for (int i = 0; i < quantidade; ++i)
  {
    const std::vector<std::string> campos = arquivo.registro();
    if (campos.empty())
    {
      arquivo.erro("faltou o ID do aluno no perfil");
    }
    const int aluno = indices.buscar(arquivo.inteiro(campos[0]));
    if (aluno == -1 || temPerfil[aluno])
    {
      arquivo.erro("perfil de aluno desconhecido ou repetido");
    }
    dados.alunos[aluno].perfil.assign(campos.begin() + 1, campos.end());
    temPerfil[aluno] = true;
  }
  arquivo.exigirFim();
}
