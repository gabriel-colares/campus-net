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
#include "componentes.hpp"
#include "dfs.hpp"
#include "influence.hpp"
#include "inversions.hpp"
#include "lcs.hpp"
#include "leitores.hpp"
#include "merge_sort.hpp"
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

// Carrega os cinco arquivos com o leitor do projeto (leitores.hpp), o mesmo da
// opção 1. Os alunos ficam nos índices 0..n-1 de dados.alunos, na ordem do arquivo;
// o id original de cada um é dados.alunos[i].id. Erro de leitura vira mensagem.
bool LoadCampus(std::ostream& out, const std::string& dataDir, DadosCampus& dados,
                bool needStudents = true) {
    try {
        dados = carregarDados(dataDir);
    } catch (const std::runtime_error& error) {
        out << "Erro ao carregar dados: " << error.what() << '\n';
        return false;
    }
    if (needStudents && dados.alunos.empty()) {
        out << "Não há alunos cadastrados em alunos.txt.\n";
        return false;
    }
    return true;
}

// "Gabriel Soares Colares (105)": nome do aluno (com '_' trocado por espaço)
// seguido do id original.
std::string Student(const DadosCampus& dados, int index) {
    std::string name = dados.alunos[index].nome;
    for (char& c : name) {
        if (c == '_') c = ' ';
    }
    return name + " (" + std::to_string(dados.alunos[index].id) + ")";
}

// Lê dois ids originais da linha e devolve os índices internos dos dois alunos.
bool ReadTwoStudents(const DadosCampus& dados, const std::string& line, int& a, int& b) {
    int idA, idB;
    if (!ParseTwoInts(line, idA, idB)) return false;
    a = dados.indicesAlunos.buscar(idA);
    b = dados.indicesAlunos.buscar(idB);
    return a != -1 && b != -1;
}

// Índices dos alunos em ordem crescente de id original (mergesort, O(n lg n)).
// O RF5 trabalha nessa ordem: assim, desempatar pelo menor índice é o mesmo que
// desempatar pelo menor id, como pede o enunciado, mesmo que os ids não sejam 0..n-1.
std::vector<int> IndicesById(const DadosCampus& dados) {
    std::vector<int> order(dados.alunos.size());
    for (std::size_t i = 0; i < order.size(); ++i) order[i] = static_cast<int>(i);
    MergeSort(order, [&dados](int a, int b) { return dados.alunos[a].id < dados.alunos[b].id; });
    return order;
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

// ranks = posições na ordem por id; order[rank] = índice interno do aluno.
void PrintTopK(std::ostream& out, const std::vector<int>& ranks, const InfluenceRanking& r,
               const DadosCampus& dados, const std::vector<int>& order) {
    for (std::size_t i = 0; i < ranks.size(); ++i) {
        out << "  " << i + 1 << ". " << Student(dados, order[ranks[i]]) << " - "
            << Count(r.Followers(ranks[i]), "seguidor", "seguidores") << '\n';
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
    DadosCampus dados;
    if (!LoadCampus(out, dataDir, dados)) return;
    int n = static_cast<int>(dados.alunos.size());

    // As datas já foram validadas pelo leitor (AAAA-MM-DD).
    std::vector<Friendship> friendships;
    for (const Amizade& a : dados.amizades) {
        Friendship f{a.aluno1, a.aluno2, 0, 0, 0};
        ParseDate(a.data, f.year, f.month, f.day);
        friendships.push_back(f);
    }

    CommunityTracker tracker(n, friendships);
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

    // Conferência pedida no RF4: a partição do union-find deve ser a mesma dos
    // componentes encontrados pela DFS no grafo de amizades.
    bool matches = tracker.MatchesComponents(componentesAmizades(dados.grafoAmizades));
    out << "Conferência com os componentes da DFS: "
        << (matches ? "mesmas comunidades (confere)" : "NÃO confere") << ".\n";

    std::string line;
    while (AskLine(in, out, "\nDois alunos para consultar (ids x y), ou Enter para voltar: ", line) &&
           !line.empty()) {
        int x, y;
        if (!ReadTwoStudents(dados, line, x, y)) {
            out << "Entrada inválida: digite os ids de dois alunos cadastrados.\n";
            continue;
        }
        bool same = tracker.SameCommunity(x, y);
        out << (same ? "Sim" : "Não") << ": " << Student(dados, x) << " e " << Student(dados, y)
            << (same ? " estão" : " não estão") << " na mesma comunidade.\n";
    }
}

void RunInfluence(std::istream& in, std::ostream& out, const std::string& dataDir) {
    DadosCampus dados;
    if (!LoadCampus(out, dataDir, dados)) return;
    int n = static_cast<int>(dados.alunos.size());

    // O RF5 trabalha com a posição de cada aluno na ordem por id (ver IndicesById).
    std::vector<int> order = IndicesById(dados);
    std::vector<int> rankOf(n);
    for (int r = 0; r < n; ++r) rankOf[order[r]] = r;
    std::vector<Follow> follows;
    for (const Seguimento& s : dados.seguidores) {
        follows.push_back({rankOf[s.seguidor], rankOf[s.seguido]});
    }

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

    InfluenceRanking ranking(CountFollowers(n, follows), k);
    out << "Top-" << k << " alunos mais influentes:\n";
    PrintTopK(out, ranking.CurrentTopK(), ranking, dados, order);

    while (AskLine(in, out,
                   "\n[s x y] aluno x passa a seguir y (ids), [r] ranking completo, "
                   "Enter para voltar: ", line) &&
           !line.empty()) {
        std::istringstream s(line);
        std::string command;
        s >> command;
        if (command == "r") {
            std::vector<int> followers(n);
            for (int i = 0; i < n; ++i) followers[i] = ranking.Followers(i);
            out << "Ranking completo (heapsort):\n";
            PrintTopK(out, FullRanking(followers), ranking, dados, order);
        } else if (command == "s") {
            std::string rest;
            std::getline(s, rest);
            int a, b;
            if (!ReadTwoStudents(dados, rest, a, b)) {
                out << "Use: s x y, com os ids de dois alunos cadastrados.\n";
                continue;
            }
            if (a == b) {
                out << "Um aluno não pode seguir a si mesmo.\n";
                continue;
            }
            int x = rankOf[a], y = rankOf[b];
            bool already = false;
            for (const Follow& f : follows) {
                if (f.follower == x && f.followed == y) already = true;
            }
            if (already) {
                out << Student(dados, a) << " já segue " << Student(dados, b) << ".\n";
                continue;
            }
            follows.push_back({x, y});
            ranking.AddFollower(y);
            out << Student(dados, a) << " agora segue " << Student(dados, b) << ".\n";
            out << "Novo Top-" << k << ":\n";
            PrintTopK(out, ranking.CurrentTopK(), ranking, dados, order);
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
    DadosCampus dados;
    if (!LoadCampus(out, dataDir, dados, false)) return;
    std::vector<Event> events;
    for (const Evento& e : dados.eventos) {
        events.push_back({e.inicio, e.fim, e.nome});
    }
    std::vector<Event> chosen = SelectMaxEvents(events);
    out << "\nAgenda máxima: " << chosen.size() << " de " << events.size() << " eventos\n";
    for (const Event& e : chosen) {
        out << "  " << Clock(e.start) << "-" << Clock(e.end) << "  " << e.name << '\n';
    }
}

void RunRankings(std::istream& in, std::ostream& out, const std::string& dataDir) {
    DadosCampus dados;
    if (!LoadCampus(out, dataDir, dados)) return;
    // rankings[i] = ranking do aluno de índice interno i (vazio se não tiver).
    std::vector<std::vector<std::string>> rankings(dados.alunos.size());
    for (const Ranking& r : dados.rankings) {
        rankings[r.aluno] = r.itens;
    }

    std::string line;
    while (AskLine(in, out, "\nDois alunos para comparar (ids x y), ou Enter para voltar: ", line) &&
           !line.empty()) {
        int x, y;
        if (!ReadTwoStudents(dados, line, x, y)) {
            out << "Entrada inválida: digite os ids de dois alunos cadastrados.\n";
            continue;
        }
        if (rankings[x].empty() || rankings[y].empty()) {
            out << Student(dados, rankings[x].empty() ? x : y) << " não tem ranking.\n";
            continue;
        }
        long long inversions = 0;
        if (!RankingInversions(rankings[x], rankings[y], inversions)) {
            out << "Os rankings de " << Student(dados, x) << " e " << Student(dados, y)
                << " não têm os mesmos itens.\n";
            continue;
        }
        long long size = static_cast<long long>(rankings[x].size());
        out << "Inversões entre " << Student(dados, x) << " e " << Student(dados, y) << ": "
            << inversions << " (de no máximo " << size * (size - 1) / 2 << " pares)\n";
        long long brute = RankingInversionsBruteForce(rankings[x], rankings[y]);
        out << "Conferência por força bruta: " << brute
            << (brute == inversions ? " (confere)" : " (NÃO confere)") << '\n';
    }
}
