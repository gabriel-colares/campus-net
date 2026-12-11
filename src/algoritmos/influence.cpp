// influence.cpp
// Referências e origem: ver influence.hpp.
// Autor: Eduardo Bandeira

#include "algoritmos/influence.hpp"

#include "algoritmos/merge_sort.hpp"

namespace {

// Ordena ids do mais para o menos influente: "a vem antes de b".
class BeforeInfluence {
private:
    const std::vector<int>* followers_;

public:
    explicit BeforeInfluence(const std::vector<int>& followers) : followers_(&followers) {}

    bool operator()(int a, int b) const {
        int fa = (*followers_)[a], fb = (*followers_)[b];
        return fa > fb || (fa == fb && a < b);
    }
};

// Insere id no heap de tamanho máximo k, mantendo só os k melhores.
void Offer(IndexedMinHeap<WorseInfluence>& heap, const WorseInfluence& worse, int k, int id) {
    if (heap.Size() < k) {
        heap.Push(id);
    } else if (worse(heap.Top(), id)) {
        heap.Pop();  // a raiz é pior que id: sai do Top-K
        heap.Push(id);
    }
}

}  // namespace

std::vector<int> TopK(const std::vector<int>& followers, int k) {
    if (k <= 0) {
        return {};
    }
    int n = static_cast<int>(followers.size());
    WorseInfluence worse(followers);
    IndexedMinHeap<WorseInfluence> heap(n, worse);
    // Invariante: depois de examinar os alunos 0..i, heap contém os
    // min(k, i+1) melhores entre eles.
    for (int id = 0; id < n; ++id) {
        Offer(heap, worse, k, id);
    }
    std::vector<int> result = heap.Items();
    HeapSort(result, BeforeInfluence(followers));
    return result;
}

std::vector<int> FullRanking(const std::vector<int>& followers) {
    std::vector<int> ids(followers.size());
    for (int i = 0; i < static_cast<int>(ids.size()); ++i) {
        ids[i] = i;
    }
    HeapSort(ids, BeforeInfluence(followers));
    return ids;
}

InfluenceRanking::InfluenceRanking(const std::vector<int>& followers, int k)
    : followers_(followers),
      k_(k),
      top_(static_cast<int>(followers.size()), WorseInfluence(followers_)) {
    WorseInfluence worse(followers_);
    for (int id = 0; id < static_cast<int>(followers_.size()); ++id) {
        Offer(top_, worse, k_, id);
    }
}

void InfluenceRanking::AddFollower(int id) {
    ++followers_[id];
    if (top_.Contains(id)) {
        top_.Update(id);  // ficou melhor: desce no heap mínimo
    } else {
        Offer(top_, WorseInfluence(followers_), k_, id);
    }
}

std::vector<int> InfluenceRanking::CurrentTopK() const {
    std::vector<int> result = top_.Items();
    HeapSort(result, BeforeInfluence(followers_));
    return result;
}

// Cada par (seguido, seguidor) vira uma chave; depois da ordenação, chaves
// iguais ficam vizinhas e só a primeira conta.
std::vector<int> CountFollowers(int n, const std::vector<Follow>& follows) {
    std::vector<long long> keys;
    keys.reserve(follows.size());
    for (const Follow& f : follows) {
        if (f.follower != f.followed) {
            keys.push_back(1LL * f.followed * n + f.follower);
        }
    }
    MergeSort(keys);
    std::vector<int> count(n, 0);
    for (std::size_t i = 0; i < keys.size(); ++i) {
        if (i == 0 || keys[i] != keys[i - 1]) {
            ++count[static_cast<int>(keys[i] / n)];
        }
    }
    return count;
}
