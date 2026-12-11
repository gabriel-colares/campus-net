// Ação original de Eduardo Bandeira.

#include "acoes/actions.hpp"

#include <sstream>

#include "acoes/comum.hpp"
#include "algoritmos/influence.hpp"
#include "leitores/leitores.hpp"
#include "algoritmos/merge_sort.hpp"

// Índices dos alunos em ordem crescente de id original (mergesort, O(n lg n)).
// O RF5 trabalha nessa ordem: assim, desempatar pelo menor índice é o mesmo que
// desempatar pelo menor id, como pede o enunciado, mesmo que os ids não sejam 0..n-1.
static std::vector<int> IndicesById(const DadosCampus& dados) {
    std::vector<int> order(dados.alunos.size());
    for (std::size_t i = 0; i < order.size(); ++i) order[i] = static_cast<int>(i);
    MergeSort(order, [&dados](int a, int b) { return dados.alunos[a].id < dados.alunos[b].id; });
    return order;
}

// ranks = posições na ordem por id; order[rank] = índice interno do aluno.
static void PrintTopK(std::ostream& out, const std::vector<int>& ranks, const InfluenceRanking& r,
               const DadosCampus& dados, const std::vector<int>& order) {
    for (std::size_t i = 0; i < ranks.size(); ++i) {
        out << "  " << i + 1 << ". " << Student(dados, order[ranks[i]]) << " - "
            << Count(r.Followers(ranks[i]), "seguidor", "seguidores") << '\n';
    }
}

void RunInfluence(const std::string& dataDir, std::istream& in, std::ostream& out) {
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
        } else
            out << "Opção inválida.\n";
    }
}
