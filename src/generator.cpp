// generator.cpp
// Ver generator.hpp.
// Implementação escrita com auxílio de IA (Claude, Anthropic); revisada pelo autor.
// Autor: Eduardo Bandeira

#include "generator.hpp"

#include <string>

namespace {

std::string TwoDigits(int value) {
    return (value < 10 ? "0" : "") + std::to_string(value);
}

// Sorteia dois índices distintos em 0..n-1 (n >= 2).
void DistinctPair(int n, std::mt19937& rng, int& a, int& b) {
    std::uniform_int_distribution<int> pick(0, n - 1);
    a = pick(rng);
    do {
        b = pick(rng);
    } while (b == a);
}

}  // namespace

void WriteRelations(std::ostream& out, const std::vector<int>& ids, long long friendships,
                    long long follows, std::mt19937& rng) {
    int n = static_cast<int>(ids.size());
    if (n < 2) return;  // sem dois alunos distintos não há relação possível
    std::uniform_int_distribution<int> month(1, 12), day(1, 28);
    // Invariante: depois de cada linha, faltam exatamente friendships amizades e
    // follows seguimentos; o próximo tipo é sorteado na proporção do que falta,
    // então os dois tipos saem misturados e os totais batem no fim.
    while (friendships + follows > 0) {
        std::uniform_int_distribution<long long> kind(1, friendships + follows);
        int a, b;
        DistinctPair(n, rng, a, b);
        if (kind(rng) <= friendships) {
            out << "A " << ids[a] << ' ' << ids[b] << " 2026-" << TwoDigits(month(rng)) << '-'
                << TwoDigits(day(rng)) << '\n';
            --friendships;
        } else {
            out << "S " << ids[a] << ' ' << ids[b] << '\n';
            --follows;
        }
    }
}

void WriteEvents(std::ostream& out, int k, std::mt19937& rng) {
    std::uniform_int_distribution<int> start(0, 1439), duration(0, 180);
    out << k << '\n';
    for (int i = 0; i < k; ++i) {
        int s = start(rng);
        int e = s + duration(rng);
        if (e > 1440) e = 1440;
        out << i << ' ' << s << ' ' << e << " Evento_" << i << '\n';
    }
}

void WriteRankings(std::ostream& out, const std::vector<int>& ids, int items, std::mt19937& rng) {
    std::vector<int> order(items);
    for (int i = 0; i < items; ++i) order[i] = i;
    for (int id : ids) {
        // Fisher-Yates: depois do passo i, order[i..items-1] é uma escolha
        // uniforme dos itens que ainda não foram fixados.
        for (int i = items - 1; i > 0; --i) {
            std::uniform_int_distribution<int> pick(0, i);
            int j = pick(rng);
            int tmp = order[i];
            order[i] = order[j];
            order[j] = tmp;
        }
        out << id;
        for (int item : order) out << " item" << item;
        out << '\n';
    }
}
