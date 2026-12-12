#ifndef CAMPUSNET_COMPONENTES_HPP
#define CAMPUSNET_COMPONENTES_HPP

#include <vector>

#include "grafos/grafo.hpp"

// No grafo de amizades, cada aresta é representada por dois arcos.
// rotulos[i] é o índice da raiz da DFS do componente que contém o vértice i.
// A ordem é a dos índices internos de DadosCampus, a mesma usada no union-find.
std::vector<int> componentesAmizades(const Grafo &amizades);

#endif
