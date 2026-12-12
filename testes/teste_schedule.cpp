// Testes do RF7 (agenda gulosa pelo menor término).
// Rodar: cmake --build build && ctest --test-dir build --output-on-failure
#include "algoritmos/schedule.hpp"
#include <cassert>
#include <cstdio>
#include <random>
#include <vector>

// Maior número de eventos compatíveis testando todos os subconjuntos (k <= 15).
static int BruteForceMax(const std::vector<Event>& ev) {
    int k = static_cast<int>(ev.size()), best = 0;
    for (int mask = 0; mask < (1 << k); ++mask) {
        bool ok = true;
        int count = 0;
        for (int i = 0; i < k && ok; ++i) {
            if (!(mask >> i & 1)) continue;
            ++count;
            for (int j = i + 1; j < k && ok; ++j) {
                if (!(mask >> j & 1)) continue;
                bool overlap = ev[i].start < ev[j].end && ev[j].start < ev[i].end;
                if (overlap) ok = false;
            }
        }
        if (ok && count > best) best = count;
    }
    return best;
}

int main() {
    // 1. Nenhum evento.
    assert(SelectMaxEvents({}).empty());

    // 2. Exemplo do enunciado: 540-600, 570-660, 600-720 -> escolhe 2.
    std::vector<Event> ex{{540, 600, "Palestra_IA"}, {570, 660, "Hackathon"},
                          {600, 720, "Workshop_Cpp"}};
    std::vector<Event> got = SelectMaxEvents(ex);
    assert(got.size() == 2);
    assert(got[0].name == "Palestra_IA" && got[1].name == "Workshop_Cpp");

    // 3. Eventos encostados (fim == início) são compatíveis.
    assert(SelectMaxEvents({{0, 10, "a"}, {10, 20, "b"}, {20, 30, "c"}}).size() == 3);

    // 4. Mesmo horário de término: só um entra, e o primeiro da entrada é mantido.
    got = SelectMaxEvents({{0, 10, "x"}, {5, 10, "y"}});
    assert(got.size() == 1 && got[0].name == "x");

    // 4b. Duração zero no mesmo término: [3,8) e [8,8) cabem juntos.
    assert(SelectMaxEvents({{8, 8, "z"}, {3, 8, "w"}}).size() == 2);

    // 5. Contraexemplo de "menor duração": [0,10), [9,12), [11,20).
    //    Menor duração escolheria só [9,12); o ótimo tem 2.
    assert(SelectMaxEvents({{0, 10, "a"}, {9, 12, "b"}, {11, 20, "c"}}).size() == 2);

    // 6. Contraexemplo de "início mais cedo": [0,100), [1,2), [3,4).
    //    Início mais cedo escolheria só [0,100); o ótimo tem 2.
    assert(SelectMaxEvents({{0, 100, "a"}, {1, 2, "b"}, {3, 4, "c"}}).size() == 2);

    // 7. Aleatório: guloso igual à força bruta.
    std::mt19937 rng(3);
    for (int t = 0; t < 3000; ++t) {
        int k = static_cast<int>(rng() % 13);
        std::vector<Event> ev;
        for (int i = 0; i < k; ++i) {
            int s = static_cast<int>(rng() % 50);
            int len = static_cast<int>(rng() % 15);
            ev.push_back({s, s + len, "e"});
        }
        std::vector<Event> res = SelectMaxEvents(ev);
        assert(static_cast<int>(res.size()) == BruteForceMax(ev));
        for (std::size_t i = 1; i < res.size(); ++i) assert(res[i].start >= res[i - 1].end);
    }

    std::puts("teste_schedule: OK");
    return 0;
}
