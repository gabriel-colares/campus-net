// Ação original de Eduardo Bandeira.

#include "acoes/actions.hpp"

#include "acoes/comum.hpp"
#include "algoritmos/inversions.hpp"
#include "leitores/leitores.hpp"

void RunRankings(const std::string& dataDir, std::istream& in, std::ostream& out) {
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
