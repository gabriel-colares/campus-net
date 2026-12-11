// Ação original de Eduardo Bandeira.

#include "acoes/actions.hpp"

#include "acoes/comum.hpp"
#include "grafos/communities.hpp"
#include "grafos/componentes.hpp"
#include "leitores/leitores.hpp"

void RunCommunities(const std::string& dataDir, std::istream& in, std::ostream& out) {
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
    if (tracker.Reports().empty())
        out << "  Nenhuma amizade registrada.\n";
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
