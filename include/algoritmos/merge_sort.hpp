// merge_sort.hpp
// Mergesort genérico (template), estável, que também conta inversões.
// Usado no RF4 (amizades por data), no RF7 (eventos por término) e no RF8 (inversões).
//
// Referências:
//  - Material da disciplina EDA (Prof. Emmerson Santa Rita da Silva), Google Sala
//    de Aula, postagem de 19/10/2026: mergesort com intercalação estável ("<=").
//    Aqui ele foi generalizado com template e comparador, e passou a contar inversões.
// Autor: Eduardo Bandeira

#ifndef MERGE_SORT_HPP
#define MERGE_SORT_HPP

#include <cstddef>
#include <vector>

// Ordena v[lo, hi) usando aux como vetor auxiliar e devolve o número de inversões
// desse trecho, ou seja, pares (a, b) com a antes de b e less(b, a) verdadeiro.
// Invariante da intercalação: aux[lo, k) contém, em ordem, os menores elementos
// de v[lo, mid) e v[mid, hi); v[lo, i) e v[mid, j) já foram copiados.
// Recorrência: T(n) = 2T(n/2) + Θ(n)  =>  Θ(n lg n) pelo Teorema Mestre (caso 2).
template <typename T, typename Compare>
long long MergeSortRange(std::vector<T>& v, std::vector<T>& aux,
                         std::size_t lo, std::size_t hi, Compare less) {
    if (hi - lo < 2) {
        return 0;  // 0 ou 1 elemento: já ordenado, sem inversões
    }
    std::size_t mid = lo + (hi - lo) / 2;
    long long inversions = MergeSortRange(v, aux, lo, mid, less)
                         + MergeSortRange(v, aux, mid, hi, less);

    std::size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        if (less(v[j], v[i])) {
            // v[j] é menor que v[i] e que todos os que restam na esquerda:
            // forma uma inversão com cada um dos (mid - i) elementos restantes.
            inversions += static_cast<long long>(mid - i);
            aux[k++] = v[j++];
        } else {
            aux[k++] = v[i++];  // no empate fica a esquerda: ordenação estável
        }
    }
    while (i < mid) aux[k++] = v[i++];
    while (j < hi) aux[k++] = v[j++];
    for (k = lo; k < hi; ++k) {
        v[k] = aux[k];
    }
    return inversions;
}

// Ordena v segundo less (estável) e devolve o número de inversões.
// Complexidade: tempo Θ(n lg n), espaço Θ(n) para o vetor auxiliar.
template <typename T, typename Compare>
long long MergeSort(std::vector<T>& v, Compare less) {
    std::vector<T> aux(v);
    return MergeSortRange(v, aux, 0, v.size(), less);
}

// Versão com a ordem natural (operator<).
template <typename T>
long long MergeSort(std::vector<T>& v) {
    return MergeSort(v, [](const T& a, const T& b) { return a < b; });
}

#endif
