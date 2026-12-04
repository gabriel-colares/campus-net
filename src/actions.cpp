// actions.cpp
// Ver actions.hpp.
// Autor: Eduardo Bandeira

#include "actions.hpp"

#include <sstream>
#include <stdexcept>
#include <vector>

#include "bfs.hpp"
#include "communities.hpp"
#include "influence.hpp"
#include "inversions.hpp"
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

}  // namespace

void RunSeparation(std::istream& in, std::ostream& out, const std::string& dataDir) {
    try {
        const DadosCampus dados = carregarDados(dataDir);
        if (dados.alunos.empty()) {
            out << "Não há alunos cadastrados para consultar.\n";
            return;
        }

        std::string line;
        while (AskLine(in, out, "\n[c origem destino] Caminho; [d origem distância] Camada; "
                                "Enter para voltar: ", line) &&
               line.find_first_not_of(" \t") != std::string::npos) {
            std::istringstream input(line);
            std::string command, extra;
            int sourceId, argument;
            if (!(input >> command >> sourceId >> argument) || input >> extra ||
                (command != "c" && command != "d")) {
                out << "Entrada inválida. Use: c origem destino ou d origem distância.\n";
                continue;
            }

            const int source = dados.indicesAlunos.buscar(sourceId);
            if (source == -1) {
                out << "Aluno com ID " << sourceId << " não encontrado.\n";
                continue;
            }

            if (command == "c") {
                const int target = dados.indicesAlunos.buscar(argument);
                if (target == -1) {
                    out << "Aluno com ID " << argument << " não encontrado.\n";
                    continue;
                }

                const auto result = buscaEmLargura(dados.grafoAmizades, source);
                const auto path = result.caminhoAte(target);
                if (path.empty()) {
                    out << "Não há cadeia de amigos entre " << sourceId << " e " << argument << ".\n";
                    continue;
                }

                out << "Graus: " << result.distancias[target] << "\nCadeia: " << sourceId;
                for (std::size_t i = 1; i < path.size(); ++i) {
                    out << " -> " << dados.alunos[path[i]].id;
                }
                out << '\n';
            } else {
                if (argument < 0) {
                    out << "A distância deve ser maior ou igual a zero.\n";
                    continue;
                }

                const auto result = buscaEmLargura(dados.grafoAmizades, source);
                const auto layer = result.alunosADistancia(argument);
                if (layer.empty()) {
                    out << "Nenhum aluno a " << argument << " grau(s) de " << sourceId << ".\n";
                    continue;
                }

                out << "Alunos a " << argument << " grau(s) de " << sourceId << ':';
                for (const int student : layer) {
                    out << ' ' << dados.alunos[student].id;
                }
                out << '\n';
            }
        }
    } catch (const std::runtime_error& error) {
        out << "Erro ao carregar dados: " << error.what() << '\n';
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
