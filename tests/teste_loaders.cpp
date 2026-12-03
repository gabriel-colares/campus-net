// Testes da leitura e validação dos arquivos (loaders).
// Rodar: cmake --build build && ctest --test-dir build --output-on-failure
#include "loaders.hpp"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

static const std::string kData = CAMPUSNET_DATA_DIR;

static std::string Write(const std::string& name, const std::string& content) {
    std::ofstream(name) << content;
    return name;
}

int main() {
    std::string error;

    // 1. Arquivos de exemplo em data/.
    int n = -1;
    assert(LoadStudentCount(kData + "/alunos.txt", n, error) && n == 12);
    RelationsData rel;
    assert(LoadRelations(kData + "/relacoes.txt", n, rel, error));
    assert(rel.friendships.size() == 11 && rel.follows.size() == 13);
    std::vector<std::string> names;
    assert(LoadStudentNames(kData + "/alunos.txt", names, error) && names.size() == 12);
    assert(names[5] == "Gabriel Soares Colares" && names[11] == "Victoria Yasmim Miranda Maciel");
    std::vector<int> f = CountFollowers(n, rel.follows);
    assert(f[2] == 3 && f[5] == 5 && f[7] == 4 && f[11] == 1 && f[0] == 0);
    std::vector<Event> ev;
    assert(LoadEvents(kData + "/eventos.txt", ev, error) && ev.size() == 10);
    assert(ev[0].start == 480 && ev[0].end == 540 && ev[0].name == "Abertura_do_Campus");
    std::vector<std::vector<std::string>> rk;
    assert(LoadRankings(kData + "/rankings.txt", n, rk, error) && rk.size() == 12 && rk[1].size() == 10);

    // 2. Seguidores: "S x x" e linhas repetidas não contam.
    std::vector<int> g = CountFollowers(3, {{0, 1}, {0, 1}, {1, 1}, {2, 1}});
    assert(g[1] == 2 && g[0] == 0);

    // 3. Arquivos inválidos são recusados com mensagem, sem alterar a saída.
    assert(!LoadStudentCount("nao_existe.txt", n, error) && n == 12);
    assert(!LoadStudentCount(Write("t_alunos.txt", "doze\n"), n, error));
    assert(!LoadStudentCount(Write("t_alunos2.txt", "9999999999\n"), n, error));  // estoura int
    assert(!LoadStudentCount(Write("t_alunos3.txt", "2147483647\n"), n, error));  // acima do limite
    std::vector<std::string> nm;
    assert(LoadStudentNames(Write("t_nomes1.txt", "2\n1 Bia CC 3\n0 Ana_Luz CC 1\n0 perfil\n"), nm, error));
    assert(nm.size() == 2 && nm[0] == "Ana Luz" && nm[1] == "Bia");          // ordem livre, '_' vira espaço
    assert(!LoadStudentNames(Write("t_nomes2.txt", "2\n0 Ana CC 1\n"), nm, error));           // falta aluno
    assert(!LoadStudentNames(Write("t_nomes3.txt", "2\n0 Ana CC 1\n0 Bia CC 3\n"), nm, error));  // repetido
    assert(!LoadStudentNames(Write("t_nomes4.txt", "1\n0 Ana CC\n"), nm, error));             // falta período
    assert(!LoadStudentNames(Write("t_nomes5.txt", "1\n7 Ana CC 1\n"), nm, error));           // id fora
    assert(nm.size() == 2);                                                   // erro não altera
    RelationsData bad;
    assert(!LoadRelations(Write("t_rel1.txt", "A 0 9 2026-01-01\n"), 3, bad, error));  // id fora
    assert(error.find("linha 1") != std::string::npos);
    assert(!LoadRelations(Write("t_rel2.txt", "A 0 1 2026-13-01\n"), 3, bad, error));  // data
    assert(!LoadRelations(Write("t_rel3.txt", "X 0 1\n"), 3, bad, error));             // tipo
    assert(!LoadRelations(Write("t_rel4.txt", "S 0\n"), 3, bad, error));               // faltando
    assert(LoadRelations(Write("t_rel5.txt", "\nA 0 1 2026-01-01\r\n\nS 1 2\n"), 3, bad, error));
    assert(bad.friendships.size() == 1 && bad.follows.size() == 1);  // linhas vazias e \r ok
    std::vector<Event> e2;
    assert(!LoadEvents(Write("t_ev1.txt", "3\n0 10 20 a\n"), e2, error));     // quantidade errada
    assert(!LoadEvents(Write("t_ev2.txt", "1\n0 30 20 a\n"), e2, error));     // início > fim
    assert(!LoadEvents(Write("t_ev3.txt", "1\n0 x 20 a\n"), e2, error));      // número inválido
    assert(LoadEvents(Write("t_ev4.txt", "0\n"), e2, error) && e2.empty());   // nenhum evento
    std::vector<std::vector<std::string>> r2;
    assert(!LoadRankings(Write("t_rk1.txt", "0 a b\n0 b a\n"), 2, r2, error));  // aluno repetido
    assert(!LoadRankings(Write("t_rk2.txt", "5 a b\n"), 2, r2, error));         // aluno fora

    std::puts("teste_loaders: OK");
    return 0;
}
