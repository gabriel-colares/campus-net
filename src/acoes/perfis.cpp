#include "acoes/actions.hpp"

#include <algorithm>
#include <sstream>
#include <stdexcept>

#include "acoes/comum.hpp"
#include "algoritmos/lcs.hpp"
#include "leitores/leitores.hpp"

struct PerfilSemelhante
{
  const Aluno *aluno;
  double similaridade;
};

static void exibirPerfisSemelhantes(std::ostream &saida, const std::vector<Aluno> &alunos, const Aluno &origem)
{
  constexpr std::size_t limite = 5;
  std::vector<PerfilSemelhante> melhores;
  melhores.reserve(limite + 1);
  // Mantém em ordem apenas os cinco melhores candidatos já avaliados.
  for (const Aluno &aluno : alunos)
  {
    if (aluno.id == origem.id)
      continue;
    const auto comprimento = comprimentoLcsPd(origem.perfil, aluno.perfil);
    const PerfilSemelhante candidato{
      &aluno, similaridadeLcs(comprimento, origem.perfil.size(), aluno.perfil.size())
    };
    const auto posicao = std::lower_bound(melhores.begin(), melhores.end(), candidato,
      [](const PerfilSemelhante &a, const PerfilSemelhante &b)
      {
        if (a.similaridade != b.similaridade)
          return a.similaridade > b.similaridade;
        return a.aluno->id < b.aluno->id;
      });
    if (posicao == melhores.end() && melhores.size() == limite)
      continue;
    melhores.insert(posicao, candidato);
    if (melhores.size() > limite)
      melhores.pop_back();
  }

  if (melhores.empty())
  {
    saida << "Não há outros alunos para comparar.\n";
    return;
  }

  saida << "Perfis mais parecidos com o aluno " << origem.id << ":\n";
  for (std::size_t i = 0; i < melhores.size(); ++i)
  {
    const auto &perfil = melhores[i];
    saida << "  " << i + 1 << ". " << perfil.aluno->id << " (" << perfil.aluno->nome
          << "): " << perfil.similaridade << '\n';
  }
}

void consultarSimilaridade(const std::string &pasta, std::istream &entrada, std::ostream &saida)
{
  try
  {
    const DadosCampus dados = carregarDados(pasta);
    if (dados.alunos.empty())
    {
      saida << "Não há alunos cadastrados para consultar.\n";
      return;
    }

    std::string linha;
    while (AskLine(entrada, saida, "\n[c id1 id2] Comparar perfis; [t id] Top 5; "
                                   "Enter para voltar: ", linha) &&
           linha.find_first_not_of(" \t") != std::string::npos)
    {
      std::istringstream consulta(linha);
      std::string comando, extra;
      int idOrigem, idDestino = 0;
      if (!(consulta >> comando >> idOrigem) || (comando != "c" && comando != "t") ||
          (comando == "c" && !(consulta >> idDestino)) || consulta >> extra)
      {
        saida << "Entrada inválida. Use: c id1 id2 ou t id.\n";
        continue;
      }

      const int indiceOrigem = dados.indicesAlunos.buscar(idOrigem);
      if (indiceOrigem == -1)
      {
        saida << "Aluno com ID " << idOrigem << " não encontrado.\n";
        continue;
      }
      const Aluno &origem = dados.alunos[indiceOrigem];
      if (comando == "t")
      {
        exibirPerfisSemelhantes(saida, dados.alunos, origem);
        continue;
      }

      const int indiceDestino = dados.indicesAlunos.buscar(idDestino);
      if (indiceDestino == -1)
      {
        saida << "Aluno com ID " << idDestino << " não encontrado.\n";
        continue;
      }
      const Aluno &destino = dados.alunos[indiceDestino];
      const auto subsequencia = reconstruirLcs(origem.perfil, destino.perfil);
      saida << "Subsequência comum (" << subsequencia.size()
            << (subsequencia.size() == 1 ? " palavra):" : " palavras):");
      if (subsequencia.empty())
        saida << " nenhuma";
      for (const auto &palavra : subsequencia)
      {
        saida << ' ' << palavra;
      }
      saida << "\nSimilaridade: "
            << similaridadeLcs(subsequencia.size(), origem.perfil.size(), destino.perfil.size()) << '\n';
    }
  }
  catch (const std::runtime_error &erro)
  {
    saida << "Erro ao carregar dados: " << erro.what() << '\n';
  }
}
