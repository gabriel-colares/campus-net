// actions.cpp
// Ver actions.hpp.
// Autor: Eduardo Bandeira

#include "actions.hpp"

#include <algorithm>
#include <sstream>
#include <stdexcept>
#include <vector>

#include "bfs.hpp"
#include "communities.hpp"
#include "dfs.hpp"
#include "influence.hpp"
#include "inversions.hpp"
#include "lcs.hpp"
#include "leitores.hpp"
#include "loaders.hpp"
#include "schedule.hpp"

namespace {

// Mostra o prompt e lê uma linha. Devolve false se a entrada terminar.
bool AskLine(std::istream& in, std::ostream& out, const std::string& prompt, std::string& line) {
    out << prompt;
    if (!std::getline(in, line)) {
        out << '\n';
        return false;
    }
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return true;
}

// Lê exatamente dois inteiros da linha.
bool ParseTwoInts(const std::string& line, int& a, int& b) {
    std::istringstream s(line);
    std::string extra;
    return static_cast<bool>(s >> a >> b) && !(s >> extra);
}

bool ParseOneInt(const std::string& line, int& a) {
    std::istringstream s(line);
    std::string extra;
    return static_cast<bool>(s >> a) && !(s >> extra);
}

// "Gabriel Soares Colares (5)": nome do aluno seguido do id.
std::string Student(const std::vector<std::string>& names, int id) {
    return names[id] + " (" + std::to_string(id) + ")";
}

// Lê os nomes de alunos.txt e as relações; n = names.size().
bool LoadNetwork(std::ostream& out, const std::string& dataDir, std::vector<std::string>& names,
                 RelationsData& data) {
    std::string error;
    if (!LoadStudentNames(dataDir + "/alunos.txt", names, error) ||
        !LoadRelations(dataDir + "/relacoes.txt", static_cast<int>(names.size()), data, error)) {
        out << "Erro: " << error << '\n';
        return false;
    }
    if (names.empty()) {
        out << "Não há alunos cadastrados em alunos.txt.\n";
        return false;
    }
    return true;
}

// "1 comunidade", "2 comunidades".
std::string Count(int value, const std::string& singular, const std::string& plural) {
    return std::to_string(value) + " " + (value == 1 ? singular : plural);
}

std::string TwoDigits(int value) {
    return (value < 10 ? "0" : "") + std::to_string(value);
}

// Minutos desde 00:00 em "HH:MM".
std::string Clock(int minutes) {
    return TwoDigits(minutes / 60) + ":" + TwoDigits(minutes % 60);
}

void PrintTopK(std::ostream& out, const std::vector<int>& ids, const InfluenceRanking& r,
               const std::vector<std::string>& names) {
    for (std::size_t i = 0; i < ids.size(); ++i) {
        out << "  " << i + 1 << ". " << Student(names, ids[i]) << " - "
            << Count(r.Followers(ids[i]), "seguidor", "seguidores") << '\n';
    }
}

void exibirCodigosDisciplinas(std::ostream &saida, const std::vector<Disciplina> &disciplinas,
                            const std::vector<int> &indices, const char *separador)
{
  if (indices.empty())
  {
    saida << "nenhum\n";
    return;
  }
  saida << disciplinas[indices.front()].codigo;
  for (std::size_t i = 1; i < indices.size(); ++i)
  {
    saida << separador << disciplinas[indices[i]].codigo;
  }
  saida << '\n';
}

struct PerfilSemelhante
{
  const Aluno *aluno;
  double similaridade;
};

void exibirPerfisSemelhantes(std::ostream &saida, const std::vector<Aluno> &alunos, const Aluno &origem)
{
  constexpr std::size_t limite = 5;
  std::vector<PerfilSemelhante> melhores;
  melhores.reserve(limite + 1);
  // Mantém em ordem apenas os cinco melhores candidatos já avaliados.
  for (const Aluno &aluno : alunos)
  {
    if (aluno.id == origem.id)
    {
      continue;
    }
    const auto comprimento = comprimentoLcsPd(origem.perfil, aluno.perfil);
    const PerfilSemelhante candidato{
      &aluno, similaridadeLcs(comprimento, origem.perfil.size(), aluno.perfil.size())
    };
    const auto posicao = std::lower_bound(melhores.begin(), melhores.end(), candidato,
      [](const PerfilSemelhante &a, const PerfilSemelhante &b)
      {
        if (a.similaridade != b.similaridade)
        {
          return a.similaridade > b.similaridade;
        }
        return a.aluno->id < b.aluno->id;
      });
    if (posicao == melhores.end() && melhores.size() == limite)
    {
      continue;
    }
    melhores.insert(posicao, candidato);
    if (melhores.size() > limite)
    {
      melhores.pop_back();
    }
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

}  // namespace

void consultarSeparacao(std::istream &entrada, std::ostream &saida, const std::string &pasta)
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
    while (AskLine(entrada, saida, "\n[c origem destino] Caminho; [d origem distância] Camada; "
                                   "Enter para voltar: ", linha) &&
           linha.find_first_not_of(" \t") != std::string::npos)
    {
      std::istringstream consulta(linha);
      std::string comando, extra;
      int idOrigem, argumento;
      if (!(consulta >> comando >> idOrigem >> argumento) || consulta >> extra ||
          (comando != "c" && comando != "d"))
      {
        saida << "Entrada inválida. Use: c origem destino ou d origem distância.\n";
        continue;
      }

      const int origem = dados.indicesAlunos.buscar(idOrigem);
      if (origem == -1)
      {
        saida << "Aluno com ID " << idOrigem << " não encontrado.\n";
        continue;
      }

      if (comando == "c")
      {
        const int destino = dados.indicesAlunos.buscar(argumento);
        if (destino == -1)
        {
          saida << "Aluno com ID " << argumento << " não encontrado.\n";
          continue;
        }

        const auto resultado = buscaEmLargura(dados.grafoAmizades, origem);
        const auto caminho = resultado.caminhoAte(destino);
        if (caminho.empty())
        {
          saida << "Não há cadeia de amigos entre " << idOrigem << " e " << argumento << ".\n";
          continue;
        }

        saida << "Graus: " << resultado.distancias[destino] << "\nCadeia: " << idOrigem;
        for (std::size_t i = 1; i < caminho.size(); ++i)
        {
          saida << " -> " << dados.alunos[caminho[i]].id;
        }
        saida << '\n';
      }
      else
      {
        if (argumento < 0)
        {
          saida << "A distância deve ser maior ou igual a zero.\n";
          continue;
        }

        const auto resultado = buscaEmLargura(dados.grafoAmizades, origem);
        const auto camada = resultado.alunosADistancia(argumento);
        if (camada.empty())
        {
          saida << "Nenhum aluno a " << argumento << " grau(s) de " << idOrigem << ".\n";
          continue;
        }

        saida << "Alunos a " << argumento << " grau(s) de " << idOrigem << ':';
        for (const int aluno : camada)
        {
          saida << ' ' << dados.alunos[aluno].id;
        }
        saida << '\n';
      }
    }
  }
  catch (const std::runtime_error &erro)
  {
    saida << "Erro ao carregar dados: " << erro.what() << '\n';
  }
}

void consultarGrade(std::istream &entrada, std::ostream &saida, const std::string &pasta)
{
  try
  {
    const DadosCampus dados = carregarDados(pasta);
    if (dados.disciplinas.empty())
    {
      saida << "A grade não tem disciplinas cadastradas.\n";
      return;
    }

    const auto resultado = ordemTopologicaIterativa(dados.grafoGrade);
    if (resultado.ciclo.empty())
    {
      saida << "Ordem topológica: ";
      exibirCodigosDisciplinas(saida, dados.disciplinas, resultado.ordem, " -> ");
    }
    else
    {
      saida << "Ciclo de pré-requisitos: ";
      exibirCodigosDisciplinas(saida, dados.disciplinas, resultado.ciclo, " -> ");
    }

    std::string linha;
    while (AskLine(entrada, saida, "Código da disciplina para consultar pré-requisitos "
                                   "(Enter para voltar): ", linha) &&
           linha.find_first_not_of(" \t") != std::string::npos)
    {
      std::istringstream consulta(linha);
      std::string codigo, extra;
      if (!(consulta >> codigo) || consulta >> extra)
      {
        saida << "Entrada inválida. Digite apenas o código da disciplina.\n";
        continue;
      }
      const int disciplina = dados.indicesDisciplinas.buscar(codigo);
      if (disciplina == -1)
      {
        saida << "Disciplina " << codigo << " não encontrada.\n";
        continue;
      }

      const auto requisitos = listarPreRequisitos(dados.grafoGrade, disciplina);
      saida << "Pré-requisitos diretos: ";
      exibirCodigosDisciplinas(saida, dados.disciplinas, requisitos.diretos, ", ");
      saida << "Pré-requisitos indiretos: ";
      exibirCodigosDisciplinas(saida, dados.disciplinas, requisitos.indiretos, ", ");
    }
  }
  catch (const std::runtime_error &erro)
  {
    saida << "Erro ao carregar dados: " << erro.what() << '\n';
  }
}

void RunCommunities(std::istream& in, std::ostream& out, const std::string& dataDir) {
    std::vector<std::string> names;
    RelationsData data;
    if (!LoadNetwork(out, dataDir, names, data)) return;
    int n = static_cast<int>(names.size());

    CommunityTracker tracker(n, data.friendships);
    out << "\nEvolução das comunidades (" << n << " alunos):\n";
    if (tracker.Reports().empty()) {
        out << "  Nenhuma amizade registrada.\n";
    }
    for (const MonthReport& r : tracker.Reports()) {
        out << "  " << r.year << "-" << TwoDigits(r.month) << ": "
            << Count(r.communities, "comunidade", "comunidades") << ", a maior com "
            << Count(r.largest, "aluno", "alunos") << '\n';
    }
    out << "Ao final: " << Count(tracker.NumCommunities(), "comunidade", "comunidades")
        << "; a maior com " << Count(tracker.LargestCommunity(), "aluno", "alunos") << ".\n";

    std::string line;
    while (AskLine(in, out, "\nDois alunos para consultar (x y), ou Enter para voltar: ", line) &&
           !line.empty()) {
        int x, y;
        if (!ParseTwoInts(line, x, y) || x < 0 || x >= n || y < 0 || y >= n) {
            out << "Entrada inválida: digite dois ids entre 0 e " << n - 1 << ".\n";
            continue;
        }
        bool same = tracker.SameCommunity(x, y);
        out << (same ? "Sim" : "Não") << ": " << Student(names, x) << " e " << Student(names, y)
            << (same ? " estão" : " não estão") << " na mesma comunidade.\n";
    }
}

void RunInfluence(std::istream& in, std::ostream& out, const std::string& dataDir) {
    std::vector<std::string> names;
    RelationsData data;
    if (!LoadNetwork(out, dataDir, names, data)) return;
    int n = static_cast<int>(names.size());

    std::string line;
    int k = 0;
    while (true) {
        if (!AskLine(in, out, "\nQuantos alunos mostrar (K)? ", line)) return;
        if (ParseOneInt(line, k) && k > 0) break;
        out << "K deve ser um inteiro maior que zero.\n";
    }
    if (k > n) {
        out << "K maior que o número de alunos: mostrando todos os " << n << ".\n";
        k = n;
    }

    InfluenceRanking ranking(CountFollowers(n, data.follows), k);
    out << "Top-" << k << " alunos mais influentes:\n";
    PrintTopK(out, ranking.CurrentTopK(), ranking, names);

    while (AskLine(in, out,
                   "\n[s x y] x passa a seguir y, [r] ranking completo, Enter para voltar: ", line) &&
           !line.empty()) {
        std::istringstream s(line);
        std::string command;
        s >> command;
        if (command == "r") {
            std::vector<int> followers(n);
            for (int i = 0; i < n; ++i) followers[i] = ranking.Followers(i);
            out << "Ranking completo (heapsort):\n";
            std::vector<int> all = FullRanking(followers);
            PrintTopK(out, all, ranking, names);
        } else if (command == "s") {
            int x, y;
            std::string extra;
            if (!(s >> x >> y) || (s >> extra) || x < 0 || x >= n || y < 0 || y >= n) {
                out << "Use: s x y, com ids entre 0 e " << n - 1 << ".\n";
                continue;
            }
            if (x == y) {
                out << "Um aluno não pode seguir a si mesmo.\n";
                continue;
            }
            bool already = false;
            for (const Follow& f : data.follows) {
                if (f.follower == x && f.followed == y) already = true;
            }
            if (already) {
                out << Student(names, x) << " já segue " << Student(names, y) << ".\n";
                continue;
            }
            data.follows.push_back({x, y});
            ranking.AddFollower(y);
            out << Student(names, x) << " agora segue " << Student(names, y) << ".\n";
            out << "Novo Top-" << k << ":\n";
            PrintTopK(out, ranking.CurrentTopK(), ranking, names);
        } else {
            out << "Opção inválida.\n";
        }
    }
}

void consultarSimilaridade(std::istream &entrada, std::ostream &saida, const std::string &pasta)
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
      {
        saida << " nenhuma";
      }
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

void RunSchedule(std::ostream& out, const std::string& dataDir) {
    std::vector<Event> events;
    std::string error;
    if (!LoadEvents(dataDir + "/eventos.txt", events, error)) {
        out << "Erro: " << error << '\n';
        return;
    }
    std::vector<Event> chosen = SelectMaxEvents(events);
    out << "\nAgenda máxima: " << chosen.size() << " de " << events.size() << " eventos\n";
    for (const Event& e : chosen) {
        out << "  " << Clock(e.start) << "-" << Clock(e.end) << "  " << e.name << '\n';
    }
}

void RunRankings(std::istream& in, std::ostream& out, const std::string& dataDir) {
    std::vector<std::string> names;
    std::string error;
    std::vector<std::vector<std::string>> rankings;
    if (!LoadStudentNames(dataDir + "/alunos.txt", names, error) ||
        !LoadRankings(dataDir + "/rankings.txt", static_cast<int>(names.size()), rankings, error)) {
        out << "Erro: " << error << '\n';
        return;
    }
    int n = static_cast<int>(names.size());
    if (n == 0) {
        out << "Não há alunos cadastrados em alunos.txt.\n";
        return;
    }
    std::string line;
    while (AskLine(in, out, "\nDois alunos para comparar (x y), ou Enter para voltar: ", line) &&
           !line.empty()) {
        int x, y;
        if (!ParseTwoInts(line, x, y) || x < 0 || x >= n || y < 0 || y >= n) {
            out << "Entrada inválida: digite dois ids entre 0 e " << n - 1 << ".\n";
            continue;
        }
        if (rankings[x].empty() || rankings[y].empty()) {
            out << Student(names, rankings[x].empty() ? x : y) << " não tem ranking.\n";
            continue;
        }
        long long inversions = 0;
        if (!RankingInversions(rankings[x], rankings[y], inversions)) {
            out << "Os rankings de " << Student(names, x) << " e " << Student(names, y)
                << " não têm os mesmos itens.\n";
            continue;
        }
        long long size = static_cast<long long>(rankings[x].size());
        out << "Inversões entre " << Student(names, x) << " e " << Student(names, y) << ": "
            << inversions
            << " (de no máximo " << size * (size - 1) / 2 << " pares)\n";
        long long brute = RankingInversionsBruteForce(rankings[x], rankings[y]);
        out << "Conferência por força bruta: " << brute
            << (brute == inversions ? " (confere)" : " (NÃO confere)") << '\n';
    }
}
