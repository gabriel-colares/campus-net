// Testes dos cinco formatos produzidos pelo gerador de instâncias.
// Os arquivos gerados precisam ser aceitos pelo leitor do projeto (carregarDados).
// Rodar: cmake --build build && ctest --test-dir build --output-on-failure
#include "grafos/dfs.hpp"
#include "gerador/geracao.hpp"
#include "gerador/generator.hpp"
#include "algoritmos/influence.hpp"
#include "leitores/leitores.hpp"
#include <cassert>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

int main(int, char* argv[]) {
    // Alunos com ids que não são 0..n-1, como pode vir do gerador do Gabriel.
    const int n = 300;
    std::vector<int> ids;
    for (int i = 0; i < n; ++i) ids.push_back(1000 + 7 * i);

    const auto pastaBuild = std::filesystem::absolute(argv[0]).parent_path();
    const std::string dir = (pastaBuild / "t_gerador").string();
    std::filesystem::create_directories(dir);
    // 1. Os cinco arquivos gerados são aceitos pelo leitor, com as quantidades pedidas.
    std::mt19937 rng(2026);
    {
        std::ofstream alunos(dir + "/alunos.txt");
        escreverAlunos(alunos, ids, rng);
        std::ofstream grade(dir + "/grade.txt");
        escreverGrade(grade, 10, 45, rng);  // todos os pares possíveis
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
    assert(dados.disciplinas.size() == 10 && dados.preRequisitos.size() == 45);
    assert(ordemTopologicaIterativa(dados.grafoGrade).ordem.size() == 10);
    std::vector<std::vector<bool>> pares(10, std::vector<bool>(10, false));
    for (const PreRequisito &pre : dados.preRequisitos) {
        assert(pre.requisito < pre.disciplina && !pares[pre.requisito][pre.disciplina]);
        pares[pre.requisito][pre.disciplina] = true;
    }
    for (const Aluno &aluno : dados.alunos) {
        assert(aluno.perfil.size() >= 3 && aluno.perfil.size() <= 8);
    }

    // 2. Sem relação de um aluno com ele mesmo; eventos dentro do dia.
    for (const Amizade& a : dados.amizades) assert(a.aluno1 != a.aluno2);
    for (const Seguimento& s : dados.seguidores) assert(s.seguidor != s.seguido);
    for (const Evento& e : dados.eventos) assert(0 <= e.inicio && e.inicio <= e.fim && e.fim <= 1440);

    // Repetições e autoseguimento não alteram a rede nem a influência.
    {
        const Seguimento& existente = dados.seguidores.front();
        std::ofstream relacoes(dir + "/relacoes.txt", std::ios::app);
        relacoes << "S " << ids[existente.seguidor] << ' ' << ids[existente.seguido] << '\n'
                 << "S " << ids[existente.seguidor] << ' ' << ids[existente.seguidor] << '\n';
    }
    const DadosCampus comRepeticoes = carregarDados(dir);
    assert(comRepeticoes.seguidores.size() == dados.seguidores.size());
    std::vector<Follow> follows;
    for (const Seguimento& s : comRepeticoes.seguidores) {
        follows.push_back({s.seguidor, s.seguido});
    }
    const auto influencia = CountFollowers(n, follows);
    for (int i = 0; i < n; ++i) {
        assert(comRepeticoes.grafoSeguidores.grauEntrada(i) == dados.grafoSeguidores.grauEntrada(i));
        assert(comRepeticoes.grafoSeguidores.grauSaida(i) == dados.grafoSeguidores.grauSaida(i));
        assert(comRepeticoes.grafoSeguidores.grauEntrada(i) == static_cast<std::size_t>(influencia[i]));
    }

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
    std::ostringstream todosPares;
    WriteRelations(todosPares, {5, 9}, 0, 2, rng);
    assert(todosPares.str() == "S 5 9\nS 9 5\n");
    WriteEvents(noEvents, 0, rng);
    assert(noEvents.str() == "0\n");

    std::puts("teste_generator: OK");
    return 0;
}
