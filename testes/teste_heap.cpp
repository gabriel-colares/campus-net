// Testes do heap mínimo indexado e do heapsort genérico.
// Rodar: cmake --build build && ctest --test-dir build --output-on-failure
#include "estruturas/heap.hpp"
#include <cassert>
#include <cstdio>
#include <random>
#include <string>
#include <vector>

struct WorseByKey {
    const std::vector<int>* key;
    bool operator()(int a, int b) const {
        return (*key)[a] < (*key)[b] || ((*key)[a] == (*key)[b] && a > b);
    }
};

int main() {
    // 1. Heap vazio e com um elemento.
    std::vector<int> key{5, 3, 8, 3, 1};
    IndexedMinHeap<WorseByKey> h(5, WorseByKey{&key});
    assert(h.Empty() && h.Size() == 0);
    h.Push(2);
    assert(h.Top() == 2 && h.Contains(2) && !h.Contains(0));
    h.Pop();
    assert(h.Empty() && !h.Contains(2));

    // 2. Remover a raiz até esvaziar dá a ordem do pior para o melhor.
    for (int id = 0; id < 5; ++id) h.Push(id);
    assert(h.IsValidHeap());
    std::vector<int> order;
    while (!h.Empty()) { order.push_back(h.Top()); h.Pop(); assert(h.IsValidHeap()); }
    // chaves: 4->1, 3->3, 1->3, 0->5, 2->8 ; empate 1 e 3: maior id (3) é pior
    assert((order == std::vector<int>{4, 3, 1, 0, 2}));

    // 3. Operações aleatórias: Push, Pop e Update preservam o heap e as posições.
    std::mt19937 rng(11);
    for (int t = 0; t < 200; ++t) {
        int n = 1 + static_cast<int>(rng() % 50);
        std::vector<int> k(n);
        for (int& x : k) x = static_cast<int>(rng() % 10);
        IndexedMinHeap<WorseByKey> heap(n, WorseByKey{&k});
        std::vector<bool> in(n, false);
        for (int op = 0; op < 300; ++op) {
            int id = static_cast<int>(rng() % n);
            int what = static_cast<int>(rng() % 3);
            if (what == 0 && !in[id]) { heap.Push(id); in[id] = true; }
            else if (what == 1 && !heap.Empty()) { in[heap.Top()] = false; heap.Pop(); }
            else if (what == 2 && in[id]) { k[id] += static_cast<int>(rng() % 5) - 2; heap.Update(id); }
            assert(heap.IsValidHeap());
            if (!heap.Empty()) {  // a raiz é o pior entre os presentes (força bruta)
                for (int x = 0; x < n; ++x)
                    if (in[x]) assert(!WorseByKey{&k}(x, heap.Top()));
            }
        }
    }

    // 4. HeapSort: vazio, um elemento, aleatório contra força bruta, comparador decrescente.
    std::vector<int> e;
    HeapSort(e, [](int a, int b) { return a < b; });
    assert(e.empty());
    std::vector<int> one{4};
    HeapSort(one, [](int a, int b) { return a < b; });
    assert(one[0] == 4);
    for (int t = 0; t < 300; ++t) {
        int n = static_cast<int>(rng() % 80);
        std::vector<int> v(n);
        for (int& x : v) x = static_cast<int>(rng() % 30) - 15;
        HeapSort(v, [](int a, int b) { return a < b; });
        for (int i = 1; i < n; ++i) assert(v[i - 1] <= v[i]);
    }
    std::vector<std::string> s{"b", "a", "c"};
    HeapSort(s, [](const std::string& a, const std::string& b) { return a > b; });
    assert((s == std::vector<std::string>{"c", "b", "a"}));

    std::puts("teste_heap: OK");
    return 0;
}
