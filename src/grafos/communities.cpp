// communities.cpp
// Referências e origem: ver communities.hpp.
// Autor: Eduardo Bandeira

#include "grafos/communities.hpp"

#include <cstddef>

#include "algoritmos/merge_sort.hpp"

namespace {

bool ReadNumber(const std::string& text, std::size_t from, std::size_t count, int& value) {
    value = 0;
    for (std::size_t i = from; i < from + count; ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        value = value * 10 + (text[i] - '0');
    }
    return true;
}

int DateKey(const Friendship& f) { return f.year * 10000 + f.month * 100 + f.day; }

}  // namespace

bool ParseDate(const std::string& text, int& year, int& month, int& day) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') {
        return false;
    }
    int y, m, d;
    if (!ReadNumber(text, 0, 4, y) || !ReadNumber(text, 5, 2, m) || !ReadNumber(text, 8, 2, d)) {
        return false;
    }
    if (m < 1 || m > 12 || d < 1 || d > 31) {
        return false;
    }
    year = y;
    month = m;
    day = d;
    return true;
}

CommunityTracker::CommunityTracker(int n, std::vector<Friendship> friendships)
    : n_(n), uf_(n) {
    MergeSort(friendships, [](const Friendship& x, const Friendship& y) {
        return DateKey(x) < DateKey(y);
    });

    // Invariante: depois de processar as amizades até a posição i, uf_ representa
    // as comunidades formadas por elas, e reports_ tem um registro para cada mês
    // já encerrado.
    for (std::size_t i = 0; i < friendships.size(); ++i) {
        const Friendship& f = friendships[i];
        uf_.UnionSet(f.a, f.b);
        bool lastOfMonth = i + 1 == friendships.size()
                        || friendships[i + 1].year != f.year
                        || friendships[i + 1].month != f.month;
        if (lastOfMonth) {
            reports_.push_back({f.year, f.month, uf_.NumSets(), uf_.LargestSet()});
        }
    }
}

bool CommunityTracker::MatchesComponents(const std::vector<int>& labels) {
    if (static_cast<int>(labels.size()) != n_) {
        return false;
    }
    int n = n_;
    // labelOfRoot[r] = rótulo da DFS visto para a raiz r; rootOfLabel[l] = raiz
    // vista para o rótulo l. A partição bate se as duas associações forem
    // consistentes (cada raiz com um só rótulo e cada rótulo com uma só raiz).
    std::vector<int> labelOfRoot(n, -1), rootOfLabel(n, -1);
    for (int i = 0; i < n; ++i) {
        int label = labels[i];
        if (label < 0 || label >= n) {
            return false;
        }
        int root = uf_.FindSet(i);
        if (labelOfRoot[root] == -1 && rootOfLabel[label] == -1) {
            labelOfRoot[root] = label;
            rootOfLabel[label] = root;
        } else if (labelOfRoot[root] != label || rootOfLabel[label] != root) {
            return false;
        }
    }
    return true;
}
