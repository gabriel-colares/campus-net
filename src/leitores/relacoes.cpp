#include "leitores/leitores.hpp"

#include <utility>

#include "leitores/arquivo.hpp"
#include "estruturas/indice.hpp"

static bool dataValida(const std::string &data)
{
  if (data.size() != 10 || data[4] != '-' || data[7] != '-')
  {
    return false;
  }
  for (std::size_t i = 0; i < data.size(); ++i)
  {
    if (i != 4 && i != 7 && (data[i] < '0' || data[i] > '9'))
    {
      return false;
    }
  }
  const int ano = std::stoi(data.substr(0, 4));
  const int mes = std::stoi(data.substr(5, 2));
  const int dia = std::stoi(data.substr(8, 2));
  if (ano == 0 || mes < 1 || mes > 12 || dia < 1)
  {
    return false;
  }
  const int dias[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  const bool bissexto = ano % 4 == 0 && (ano % 100 != 0 || ano % 400 == 0);
  return dia <= dias[mes - 1] + (mes == 2 && bissexto);
}

// As relações aceitas preservam a ordem de entrada dentro de cada tipo.
// Cada seguimento entre alunos distintos entra na rede uma única vez.
// Tempo esperado linear no arquivo; espaço O(s) para s seguimentos distintos.
void lerRelacoes(Arquivo arquivo, DadosCampus &dados, const Indice<int> &indices)
{
  const long long quantidadeAlunos = dados.alunos.size();
  Indice<long long> seguimentos;
  std::vector<std::string> campos;
  while (arquivo.proximaLinha(campos))
  {
    if (campos.empty())
    {
      continue;
    }
    const bool amizade = campos[0] == "A" && campos.size() == 4;
    const bool seguidor = campos[0] == "S" && campos.size() == 3;
    if (!amizade && !seguidor)
    {
      arquivo.erro("esperado: A id1 id2 AAAA-MM-DD ou S id1 id2");
    }
    const int primeiroAluno = indices.buscar(arquivo.inteiro(campos[1]));
    const int segundoAluno = indices.buscar(arquivo.inteiro(campos[2]));
    if (primeiroAluno == -1 || segundoAluno == -1)
    {
      arquivo.erro("relação referencia aluno não cadastrado");
    }
    if (amizade)
    {
      if (!dataValida(campos[3]))
      {
        arquivo.erro("data de amizade inválida");
      }
      Amizade relacao;
      relacao.aluno1 = primeiroAluno;
      relacao.aluno2 = segundoAluno;
      relacao.data = campos[3];
      dados.amizades.push_back(std::move(relacao));
    }
    else if (primeiroAluno != segundoAluno)
    {
      const long long chave = primeiroAluno * quantidadeAlunos + segundoAluno;
      if (seguimentos.inserir(chave, 0))
      {
        dados.seguidores.push_back({primeiroAluno, segundoAluno});
      }
    }
  }
}
