// Testes das opções 4, 5, 7 e 8 do menu, com os arquivos de dados/.
// Rodar: cmake --build build && ctest --test-dir build --output-on-failure
#include "acoes/actions.hpp"
#include <cassert>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

static bool Has(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

// Inverte a ordem dos IDs para conferir o desempate pelo ID cadastrado.
static std::string NewId(const std::string& oldId) {
    return std::to_string(111 - std::stoi(oldId));
}

// Copia o arquivo trocando os ids nas posições de campo indicadas (0 = primeiro campo),
// preservando a primeira linha quando ela contém a quantidade de alunos.
static void CopyWithIds(const std::string& from, const std::string& to,
                        const std::vector<int>& fields, bool hasHeader = false) {
    std::ifstream in(from);
    std::ofstream out(to);
    std::string line;
    if (hasHeader && std::getline(in, line)) out << line << '\n';
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        std::istringstream s(line);
        std::vector<std::string> t;
        std::string word;
        while (s >> word) t.push_back(word);
        for (int f : fields) {
            if (f < static_cast<int>(t.size())) t.at(f) = NewId(t.at(f));
        }
        for (std::size_t i = 0; i < t.size(); ++i) out << (i ? " " : "") << t.at(i);
        out << '\n';
    }
}

int main(int, char* argv[]) {
    const std::string kData = "dados";

    // RF4: evolução mensal e consultas.
    std::istringstream in4("0 11\n0 9\n20 30\n0 42\n99 1\n\n");
    std::ostringstream out4;
    RunCommunities(kData, in4, out4);
    std::string s4 = out4.str();
    assert(Has(s4, "2026-02: 40 comunidades, a maior com 3 alunos"));
    assert(Has(s4, "2026-04: 37 comunidades, a maior com 6 alunos"));
    assert(Has(s4, "2026-08: 31 comunidades, a maior com 12 alunos"));
    assert(Has(s4, "2026-09: 29 comunidades, a maior com 12 alunos"));
    assert(Has(s4, "Sim: Amarildo da Silva Chagas Júnior (0) e Victoria Yasmim Miranda Maciel (11) estão"));
    assert(Has(s4, "Sim: Lia Figueira (20) e Nina Lago (30) estão"));
    assert(Has(s4, "Rui Vale (42) não estão na mesma comunidade"));
    assert(Has(s4, "Entrada inválida"));

    // RF5: Top-3, novo seguidor e ranking completo.
    std::istringstream in5("0\n4\ns 0 2\ns 0 2\ns 1 1\ns 42 24\nr\n\n");
    std::ostringstream out5;
    RunInfluence(kData, in5, out5);
    std::string s5 = out5.str();
    assert(Has(s5, "K deve ser um inteiro maior que zero"));
    assert(Has(s5, "1. Gabriel Soares Colares (5) - 5 seguidores"));
    assert(Has(s5, "2. Júlio César Sampaio Maricaua (7) - 4 seguidores"));
    assert(Has(s5, "3. Antonio Kassio Aragão da Cunha (2) - 3 seguidores"));
    assert(Has(s5, "4. Lia Figueira (20) - 2 seguidores"));
    assert(Has(s5, "Amarildo da Silva Chagas Júnior (0) já segue Antonio Kassio Aragão da Cunha (2)"));
    assert(Has(s5, "não pode seguir a si mesmo"));
    assert(Has(s5, "Rui Vale (42) agora segue Caio Ponte (24)"));
    assert(Has(s5, "4. Caio Ponte (24) - 3 seguidores"));
    assert(Has(s5, "Ranking completo"));

    // RF5: K maior que n.
    std::istringstream in5b("50\n\n");
    std::ostringstream out5b;
    RunInfluence(kData, in5b, out5b);
    assert(Has(out5b.str(), "mostrando todos os 42") && Has(out5b.str(), "Top-42 alunos"));

    // RF7: agenda máxima.
    std::ostringstream out7;
    RunSchedule(kData, out7);
    assert(Has(out7.str(), "Agenda máxima: 9 de 14 eventos"));
    assert(Has(out7.str(), "08:00-09:00  Abertura_do_Campus"));
    assert(!Has(out7.str(), "Credenciamento"));
    assert(Has(out7.str(), "Mostra_de_Extensao"));

    // RF8: inversões.
    std::istringstream in8("0 1\n0 2\n0 3\n0 24\n0 42\n\n");
    std::ostringstream out8;
    RunRankings(kData, in8, out8);
    std::string s8 = out8.str();
    assert(Has(s8, "Inversões entre Amarildo da Silva Chagas Júnior (0) e Ana Beatriz Sotero Mendonça (1): 45 (de no máximo 45 pares)"));
    assert(Has(s8, "Antonio Kassio Aragão da Cunha (2): 0"));
    assert(Has(s8, "Breno Daniel Barboza Ribeiro (3): 9"));
    assert(Has(s8, "Conferência por força bruta: 45 (confere)"));
    assert(Has(s8, "Caio Ponte (24): 1 (de no máximo 45 pares)"));
    assert(Has(s8, "Rui Vale (42) não têm os mesmos itens"));

    // RF4: conferência com os componentes da DFS.
    assert(Has(s4, "Conferência com os componentes da DFS: mesmas comunidades (confere)"));

    // Ids não consecutivos e em ordem decrescente no arquivo:
    // as opções 4, 5 e 8 aceitam os mesmos ids da opção 1.
    // Mantém os arquivos gerados junto ao executável, fora da raiz do projeto.
    const auto pastaBuild = std::filesystem::absolute(argv[0]).parent_path();
    const std::string ids = (pastaBuild / "t_ids_invertidos").string();
    std::filesystem::create_directories(ids);
    CopyWithIds(kData + "/alunos.txt", ids + "/alunos.txt", {0}, true);
    CopyWithIds(kData + "/relacoes.txt", ids + "/relacoes.txt", {1, 2});
    CopyWithIds(kData + "/rankings.txt", ids + "/rankings.txt", {0});
    const auto overwrite = std::filesystem::copy_options::overwrite_existing;
    std::filesystem::copy_file(kData + "/eventos.txt", ids + "/eventos.txt", overwrite);
    std::filesystem::copy_file(kData + "/grade.txt", ids + "/grade.txt", overwrite);

    std::istringstream inIds4("111 100\n0 11\n\n");
    std::ostringstream outIds4;
    RunCommunities(ids, inIds4, outIds4);
    std::string t4 = outIds4.str();
    assert(Has(t4, "2026-08: 31 comunidades, a maior com 12 alunos"));
    assert(Has(t4, "(confere)"));
    assert(Has(t4, "Sim: Amarildo da Silva Chagas Júnior (111) e Victoria Yasmim Miranda Maciel (100) estão"));
    assert(Has(t4, "Entrada inválida"));  // 0 e 11 não são mais ids cadastrados

    // RF5: mesmo Top-3; no empate (0 seguidores), o menor id original vem primeiro.
    std::istringstream inIds5("42\ns 111 109\n\n");
    std::ostringstream outIds5;
    RunInfluence(ids, inIds5, outIds5);
    std::string t5 = outIds5.str();
    assert(Has(t5, "1. Gabriel Soares Colares (106) - 5 seguidores"));
    assert(Has(t5, "3. Antonio Kassio Aragão da Cunha (109) - 3 seguidores"));
    assert(Has(t5, "4. Caio Ponte (87) - 2 seguidores"));
    assert(Has(t5, "5. Lia Figueira (91) - 2 seguidores"));
    assert(Has(t5, "35. Raimundo Nonato Carvalho de Araujo (101) - 0 seguidores"));
    assert(Has(t5, "42. Amarildo da Silva Chagas Júnior (111) - 0 seguidores"));
    assert(Has(t5, "Amarildo da Silva Chagas Júnior (111) já segue Antonio Kassio Aragão da Cunha (109)"));

    // RF8: os mesmos resultados com os ids novos.
    std::istringstream inIds8("111 110\n111 108\n\n");
    std::ostringstream outIds8;
    RunRankings(ids, inIds8, outIds8);
    std::string t8 = outIds8.str();
    assert(Has(t8, "Ana Beatriz Sotero Mendonça (110): 45 (de no máximo 45 pares)"));
    assert(Has(t8, "Breno Daniel Barboza Ribeiro (108): 9"));

    // Pasta de dados inexistente: mensagem de erro, sem travar.
    std::istringstream empty("");
    std::ostringstream outErr;
    RunCommunities("pasta_que_nao_existe", empty, outErr);
    assert(Has(outErr.str(), "Erro ao carregar dados") && Has(outErr.str(), "não foi possível abrir"));

    std::puts("teste_actions: OK");
    return 0;
}
