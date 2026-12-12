// schedule.cpp
// Referências e origem: ver schedule.hpp.
// Autor: Eduardo Bandeira

#include "algoritmos/schedule.hpp"

#include "algoritmos/merge_sort.hpp"

std::vector<Event> SelectMaxEvents(std::vector<Event> events) {
    // Ordena por término; no empate, quem começa antes vem primeiro. Assim um
    // evento de duração zero [t, t) fica depois de [s, t) e os dois podem entrar.
    MergeSort(events, [](const Event& x, const Event& y) {
        return x.end < y.end || (x.end == y.end && x.start < y.start);
    });

    std::vector<Event> chosen;
    // Invariante: chosen é um conjunto compatível de tamanho máximo entre os
    // eventos já examinados, e o último escolhido tem o menor término possível.
    for (const Event& e : events) {
        if (chosen.empty() || e.start >= chosen.back().end) {
            chosen.push_back(e);
        }
    }
    return chosen;
}
