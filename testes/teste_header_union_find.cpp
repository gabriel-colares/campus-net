// Testa se union_find.hpp pode ser usado com segurança pelos outros módulos.
// Com o código original do vídeo este arquivo NÃO compila:
#include "estruturas/union_find.hpp"
#include "estruturas/union_find.hpp"   // acontece quando main.cpp e comunidades.hpp incluem o mesmo cabeçalho
#include <cstdio>
#include <vector>


std::vector<int> distance; //nome generico

int main() {
    distance.assign(3, -1);
    UnionFind uf(3);
    uf.UnionSet(0, 1);
    std::puts(distance[0] == -1 && uf.IsSameSet(0, 1) ? "test_header_union_find: OK" : "FALHOU");
    return 0;
}