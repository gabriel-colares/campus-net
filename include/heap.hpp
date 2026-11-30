// heap.hpp
// Heap mínimo indexado (com vetor de posições) e heapsort genérico.
// Usados no RF5 (Top-K de influência) e no experimento E1.
//
// Referências:
//  - Material da disciplina EDA (Prof. Emmerson Santa Rita da Silva), Google Sala
//    de Aula: "Heap Sort em C++ com sift-up e sift-down" (postagem de 19/10/2026),
//    base de SiftUp, SiftDown, da construção de Floyd e da verificação IsValidHeap;
//    "Código de Huffman" (18/11/2026), comparador de heap MÍNIMO; atividade
//    "Exercícios de fixação - Heap".
//     testada contra força bruta e revisada pelo autor.
// Autor: Eduardo Bandeira

#ifndef HEAP_HPP
#define HEAP_HPP

#include <cstddef>
#include <vector>

// Heap de ids 0..n-1 em que a raiz é o elemento "pior" segundo worse(a, b).
// Guarda a posição de cada id (pos_), o que permite atualizar a prioridade de um
// id que já está no heap em O(lg m), sem reconstruir (m = tamanho do heap).
// Propriedade do heap: para todo i > 0, worse(heap_[i], heap_[Parent(i)]) é falso.
template <typename Worse>
class IndexedMinHeap {
private:
    std::vector<int> heap_;  // ids em ordem de heap; heap_[0] é o pior
    std::vector<int> pos_;   // pos_[id] = índice de id em heap_, ou -1 se ausente
    Worse worse_;

    static std::size_t Parent(std::size_t i) { return (i - 1) / 2; }
    static std::size_t Left(std::size_t i) { return 2 * i + 1; }
    static std::size_t Right(std::size_t i) { return 2 * i + 2; }

    // Único lugar que troca elementos: mantém pos_ sempre coerente com heap_.
    void Swap(std::size_t i, std::size_t j) {
        int a = heap_[i];
        heap_[i] = heap_[j];
        heap_[j] = a;
        pos_[heap_[i]] = static_cast<int>(i);
        pos_[heap_[j]] = static_cast<int>(j);
    }

    // Sobe heap_[i] enquanto ele for pior que o pai. O(lg m).
    // Invariante: a propriedade vale em todo o heap, exceto talvez entre i e o pai.
    void SiftUp(std::size_t i) {
        while (i > 0 && worse_(heap_[i], heap_[Parent(i)])) {
            Swap(i, Parent(i));
            i = Parent(i);
        }
    }

    // Desce heap_[i] enquanto algum filho for pior que ele. O(lg m).
    // Invariante: a propriedade vale em todo o heap, exceto talvez entre i e os filhos.
    void SiftDown(std::size_t i) {
        std::size_t m = heap_.size();
        while (Left(i) < m) {
            std::size_t child = Left(i);  // escolhe o PIOR dos dois filhos
            if (Right(i) < m && worse_(heap_[Right(i)], heap_[child])) {
                child = Right(i);
            }
            if (!worse_(heap_[child], heap_[i])) {
                break;  // nenhum filho é pior: propriedade restaurada
            }
            Swap(i, child);
            i = child;
        }
    }

public:
    // n = quantidade de ids possíveis (0..n-1). Complexidade: O(n).
    IndexedMinHeap(int n, Worse worse) : pos_(n, -1), worse_(worse) {}

    bool Empty() const { return heap_.empty(); }
    int Size() const { return static_cast<int>(heap_.size()); }
    bool Contains(int id) const { return pos_[id] != -1; }

    // Pior elemento. Pré-condição: heap não vazio. O(1).
    int Top() const { return heap_[0]; }

    // Insere id. Pré-condição: id ainda não está no heap. O(lg m).
    void Push(int id) {
        heap_.push_back(id);
        pos_[id] = static_cast<int>(heap_.size() - 1);
        SiftUp(heap_.size() - 1);
    }

    // Remove o pior elemento. Pré-condição: heap não vazio. O(lg m).
    void Pop() {
        pos_[heap_[0]] = -1;
        heap_[0] = heap_.back();
        heap_.pop_back();
        if (!heap_.empty()) {
            pos_[heap_[0]] = 0;
            SiftDown(0);
        }
    }

    // A prioridade de id mudou (fora do heap): restaura a propriedade sem
    // reconstruir. Só um dos dois movimentos tem efeito. O(lg m).
    void Update(int id) {
        std::size_t i = static_cast<std::size_t>(pos_[id]);
        SiftUp(i);
        SiftDown(static_cast<std::size_t>(pos_[id]));
    }

    // Ids na ordem interna do heap (não ordenados).
    const std::vector<int>& Items() const { return heap_; }

    // Para testes: confere a propriedade do heap e a coerência de pos_. O(m).
    bool IsValidHeap() const {
        for (std::size_t i = 0; i < heap_.size(); ++i) {
            if (pos_[heap_[i]] != static_cast<int>(i)) return false;
            if (i > 0 && worse_(heap_[i], heap_[Parent(i)])) return false;
        }
        return true;
    }
};

// Desce v[i] num max-heap (segundo less) formado pelos n primeiros elementos.
template <typename T, typename Less>
void HeapSortSiftDown(std::vector<T>& v, std::size_t i, std::size_t n, Less less) {
    while (2 * i + 1 < n) {
        std::size_t child = 2 * i + 1;  // escolhe o MAIOR dos dois filhos
        if (child + 1 < n && less(v[child], v[child + 1])) {
            ++child;
        }
        if (!less(v[i], v[child])) {
            break;
        }
        T tmp = v[i];
        v[i] = v[child];
        v[child] = tmp;
        i = child;
    }
}

// Ordena v em ordem crescente segundo less (não estável).
// 1) construção do max-heap por sift-down (Floyd), O(n);
// 2) n-1 vezes: leva o maior para o fim e restaura o heap, O(n lg n).
// Complexidade: Θ(n lg n) no pior caso, O(1) de memória extra.
template <typename T, typename Less>
void HeapSort(std::vector<T>& v, Less less) {
    std::size_t n = v.size();
    for (std::size_t i = n / 2; i-- > 0;) {
        HeapSortSiftDown(v, i, n, less);
    }
    for (std::size_t end = n; end > 1; --end) {
        T tmp = v[0];
        v[0] = v[end - 1];
        v[end - 1] = tmp;
        HeapSortSiftDown(v, 0, end - 1, less);
    }
}

#endif
