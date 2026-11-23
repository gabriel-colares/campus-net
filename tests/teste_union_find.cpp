// Testes do union-find (RF4).
// Compilar: g++ -std=c++17 -Wall -Wextra -O2 -Isrc testes/test_union_find.cpp -o test_uf
// Com o código original do vídeo este arquivo NÃO compila: os métodos são privados
// e não existem union_set com retorno bool, num_sets, largest_set e set_size.
#include "union_find.hpp"
#include <cassert>
#include <cstdio>

int main() {
    // 1. A classe precisa ser usável de fora (construtor e métodos públicos).
    union_find uf(5);

    // 2. RF4: começa com n comunidades, a maior com 1 aluno.
    assert(uf.num_sets() == 5);
    assert(uf.largest_set() == 1);

    // 3. Exemplo de relacoes.txt do enunciado, mês a mês.
    assert(uf.union_set(0, 1) == true);   // fev
    assert(uf.union_set(1, 2) == true);
    assert(uf.num_sets() == 3 && uf.largest_set() == 3);
    assert(uf.union_set(3, 4) == true);   // mar
    assert(uf.num_sets() == 2 && uf.largest_set() == 3);
    assert(uf.union_set(2, 3) == true);   // abr
    assert(uf.num_sets() == 1 && uf.largest_set() == 5);

    // 4. União repetida ou de um aluno com ele mesmo não altera a contagem.
    union_find r(3);
    assert(r.union_set(0, 1) == true);
    assert(r.union_set(1, 0) == false);
    assert(r.union_set(2, 2) == false);
    assert(r.num_sets() == 2 && r.largest_set() == 2);

    // 5. Consultas de conectividade e tamanho.
    assert(r.is_same_set(0, 1) && !r.is_same_set(0, 2));
    assert(r.set_size(0) == 2 && r.set_size(2) == 1);

    // 6. Caso-limite: nenhum aluno.
    union_find vazio(0);
    assert(vazio.num_sets() == 0 && vazio.largest_set() == 0);

    std::puts("test_union_find: OK");
    return 0;
}
