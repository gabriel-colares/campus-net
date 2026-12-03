// Testes das opções 4, 5, 7 e 8 do menu, com os arquivos de data/.
// Rodar: cmake --build build && ctest --test-dir build --output-on-failure
#include "actions.hpp"
#include <cassert>
#include <cstdio>
#include <sstream>
#include <string>

static const std::string kData = CAMPUSNET_DATA_DIR;

static bool Has(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

int main() {
    // RF4: evolução mensal e consultas.
    std::istringstream in4("0 11\n0 9\n99 1\n\n");
    std::ostringstream out4;
    RunCommunities(in4, out4, kData);
    std::string s4 = out4.str();
    assert(Has(s4, "2026-02: 10 comunidades, a maior com 3 alunos"));
    assert(Has(s4, "2026-04: 7 comunidades, a maior com 6 alunos"));
    assert(Has(s4, "2026-08: 1 comunidade, a maior com 12 alunos"));
    assert(Has(s4, "Sim: Amarildo da Silva Chagas Júnior (0) e Victoria Yasmim Miranda Maciel (11) estão"));
    assert(Has(s4, "Entrada inválida"));

    // RF5: Top-3, novo seguidor e ranking completo.
    std::istringstream in5("0\n3\ns 0 2\ns 0 2\ns 1 1\nr\n\n");
    std::ostringstream out5;
    RunInfluence(in5, out5, kData);
    std::string s5 = out5.str();
    assert(Has(s5, "K deve ser um inteiro maior que zero"));
    assert(Has(s5, "1. Gabriel Soares Colares (5) - 5 seguidores"));
    assert(Has(s5, "2. Júlio César Sampaio Maricaua (7) - 4 seguidores"));
    assert(Has(s5, "3. Antonio Kassio Aragão da Cunha (2) - 3 seguidores"));
    assert(Has(s5, "Amarildo da Silva Chagas Júnior (0) já segue Antonio Kassio Aragão da Cunha (2)"));
    assert(Has(s5, "não pode seguir a si mesmo"));
    assert(Has(s5, "Ranking completo"));

    // RF5: K maior que n.
    std::istringstream in5b("50\n\n");
    std::ostringstream out5b;
    RunInfluence(in5b, out5b, kData);
    assert(Has(out5b.str(), "mostrando todos os 12") && Has(out5b.str(), "Top-12 alunos"));

    // RF7: agenda máxima.
    std::ostringstream out7;
    RunSchedule(out7, kData);
    assert(Has(out7.str(), "Agenda máxima: 7 de 10 eventos"));
    assert(Has(out7.str(), "08:00-09:00  Abertura_do_Campus"));

    // RF8: inversões.
    std::istringstream in8("0 1\n0 2\n0 3\n\n");
    std::ostringstream out8;
    RunRankings(in8, out8, kData);
    std::string s8 = out8.str();
    assert(Has(s8, "Inversões entre Amarildo da Silva Chagas Júnior (0) e Ana Beatriz Sotero Mendonça (1): 45 (de no máximo 45 pares)"));
    assert(Has(s8, "Antonio Kassio Aragão da Cunha (2): 0"));
    assert(Has(s8, "Breno Daniel Barboza Ribeiro (3): 9"));
    assert(Has(s8, "Conferência por força bruta: 45 (confere)"));

    // Pasta de dados inexistente: mensagem de erro, sem travar.
    std::istringstream empty("");
    std::ostringstream outErr;
    RunCommunities(empty, outErr, "pasta_que_nao_existe");
    assert(Has(outErr.str(), "Erro: não foi possível abrir"));

    std::puts("teste_actions: OK");
    return 0;
}
