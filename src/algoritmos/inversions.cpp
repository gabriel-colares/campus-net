// inversions.cpp
// Referências e origem: ver inversions.hpp.
// Autor: Eduardo Bandeira

#include "algoritmos/inversions.hpp"

#include <cstddef>

#include "algoritmos/merge_sort.hpp"

long long CountInversions(const std::vector<int>& seq) {
    std::vector<int> copy(seq);  // o mergesort ordena no lugar; preserva a entrada
    return MergeSort(copy);
}

long long CountInversionsBruteForce(const std::vector<int>& seq) {
    long long inversions = 0;
    for (std::size_t i = 0; i < seq.size(); ++i) {
        for (std::size_t j = i + 1; j < seq.size(); ++j) {
            if (seq[j] < seq[i]) {
                ++inversions;
            }
        }
    }
    return inversions;
}

namespace {

struct ItemPosition {
    std::string item;
    int position;  // posição do item no ranking a
};

// Busca binária de item em sorted (ordenado por item). Devolve a posição no
// ranking a, ou -1 se não existir. Complexidade: O(lg n).
int FindPosition(const std::vector<ItemPosition>& sorted, const std::string& item) {
    std::size_t lo = 0, hi = sorted.size();
    // Invariante: se item existe, está em sorted[lo, hi).
    while (lo < hi) {
        std::size_t mid = lo + (hi - lo) / 2;
        if (sorted[mid].item < item) {
            lo = mid + 1;
        } else if (item < sorted[mid].item) {
            hi = mid;
        } else {
            return sorted[mid].position;
        }
    }
    return -1;
}

}  // namespace

bool RankingInversions(const std::vector<std::string>& a,
                       const std::vector<std::string>& b,
                       long long& inversions) {
    if (a.size() != b.size()) {
        return false;
    }

    // Mapeia cada item de a para a sua posição, sem std::map: ordena os pares
    // (item, posição) pelo item e depois usa busca binária.
    std::vector<ItemPosition> sorted;
    sorted.reserve(a.size());
    for (std::size_t i = 0; i < a.size(); ++i) {
        sorted.push_back({a[i], static_cast<int>(i)});
    }
    MergeSort(sorted, [](const ItemPosition& x, const ItemPosition& y) {
        return x.item < y.item;
    });
    for (std::size_t i = 1; i < sorted.size(); ++i) {
        if (sorted[i].item == sorted[i - 1].item) {
            return false;  // item repetido em a
        }
    }

    // seq[k] = posição em a do k-ésimo item de b. As inversões de seq são os
    // pares de itens que os dois alunos ordenaram de forma diferente.
    std::vector<int> seq;
    seq.reserve(b.size());
    std::vector<bool> used(a.size(), false);
    for (const std::string& item : b) {
        int pos = FindPosition(sorted, item);
        if (pos < 0 || used[pos]) {
            return false;  // item que não está em a, ou repetido em b
        }
        used[pos] = true;
        seq.push_back(pos);
    }

    inversions = CountInversions(seq);
    return true;
}

long long RankingInversionsBruteForce(const std::vector<std::string>& a,
                                      const std::vector<std::string>& b) {
    // posição em a de cada item de b, procurando item por item (sem std::map)
    std::vector<int> seq(b.size());
    for (std::size_t k = 0; k < b.size(); ++k) {
        for (std::size_t i = 0; i < a.size(); ++i) {
            if (a[i] == b[k]) {
                seq[k] = static_cast<int>(i);
                break;
            }
        }
    }
    return CountInversionsBruteForce(seq);
}
