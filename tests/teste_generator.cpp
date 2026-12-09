// Testes do gerador de relações, eventos e rankings.
// Os arquivos gerados precisam ser aceitos pelo leitor do projeto (carregarDados).
// Rodar: cmake --build build && ctest --test-dir build --output-on-failure
#include "generator.hpp"
#include "leitores.hpp"
#include <cassert>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

static const std::string kData = CAMPUSNET_DATA_DIR;

int main() {
    // Alunos com ids que não são 0..n-1, como pode vir do gerador do Gabriel.
    const int n = 300;
    std::vector<int> ids;
    for (int i = 0; i < n; ++i) ids.push_back(1000 + 7 * i);

    const std::string dir = "t_gerador";
    std::filesystem::create_directories(dir);
    {
        std::ofstream alunos(dir + "/alunos.txt");
        alunos << n << '\n';
        for (int id : ids) alunos << id << " Aluno_" << id << " Curso 1\n";
        for (int id : ids) alunos << id << " perfil de teste\n";
    }
    std::filesystem::copy_file(kData + "/grade.txt", dir + "/grade.txt",
                               std::filesystem::copy_options::overwrite_existing);

    // 1. Os três arquivos gerados são aceitos pelo leitor, com as quantidades pedidas.
    std::mt19937 rng(2026);
    {
        std::ofstream relacoes(dir + "/relacoes.txt");
        WriteRelations(relacoes, ids, 2000, 3000, rng);
        std::ofstream eventos(dir + "/eventos.txt");
        WriteEvents(eventos, 500, rng);
        std::ofstream rankings(dir + "/rankings.txt");
        WriteRankings(rankings, ids, 10, rng);
    }
    DadosCampus dados = carregarDados(dir);
    assert(dados.alunos.size() == static_cast<std::size_t>(n));
    assert(dados.amizades.size() == 2000 && dados.seguidores.size() == 3000);
    assert(dados.eventos.size() == 500 && dados.rankings.size() == static_cast<std::size_t>(n));

    // 2. Sem relação de um aluno com ele mesmo; eventos dentro do dia.
    for (const Amizade& a : dados.amizades) assert(a.aluno1 != a.aluno2);
    for (const Seguimento& s : dados.seguidores) assert(s.seguidor != s.seguido);
    for (const Evento& e : dados.eventos) assert(0 <= e.inicio && e.inicio <= e.fim && e.fim <= 1440);

    // 3. Mesma semente, mesmos arquivos; semente diferente, arquivos diferentes.
    std::mt19937 r1(7), r2(7), r3(8);
    std::ostringstream o1, o2, o3;
    WriteRelations(o1, ids, 50, 50, r1);
    WriteRelations(o2, ids, 50, 50, r2);
    WriteRelations(o3, ids, 50, 50, r3);
    assert(o1.str() == o2.str() && o1.str() != o3.str());

    // 4. Casos-limite: menos de 2 alunos não gera relação; k = 0 gera só a contagem.
    std::ostringstream none, noEvents;
    WriteRelations(none, {5}, 10, 10, rng);
    assert(none.str().empty());
    WriteEvents(noEvents, 0, rng);
    assert(noEvents.str() == "0\n");

    std::puts("teste_generator: OK");
    return 0;
}
