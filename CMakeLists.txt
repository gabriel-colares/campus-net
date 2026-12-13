cmake_minimum_required(VERSION 3.21)
project(campus-net VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra)

add_library(campusnet_core STATIC
  src/aritmetica.cpp
  src/acoes/agenda.cpp
  src/acoes/comum.cpp
  src/acoes/comunidades.cpp
  src/acoes/grade.cpp
  src/acoes/influencia.cpp
  src/acoes/perfis.cpp
  src/acoes/rankings.cpp
  src/acoes/rede.cpp
  src/acoes/separacao.cpp
  src/algoritmos/influence.cpp
  src/algoritmos/inversions.cpp
  src/algoritmos/lcs.cpp
  src/algoritmos/schedule.cpp
  src/benchmark/benchmark.cpp
  src/benchmark/benchmark_lcs.cpp
  src/gerador/generator.cpp
  src/gerador/geracao.cpp
  src/grafos/bfs.cpp
  src/grafos/communities.cpp
  src/grafos/componentes.cpp
  src/grafos/dfs.cpp
  src/grafos/grafo.cpp
  src/leitores/alunos.cpp
  src/leitores/arquivo.cpp
  src/leitores/eventos.cpp
  src/leitores/grade.cpp
  src/leitores/leitores.cpp
  src/leitores/rankings.cpp
  src/leitores/relacoes.cpp
)
target_include_directories(campusnet_core PUBLIC include)

add_executable(campus-net
  src/main.cpp
  src/menu.cpp
)
target_link_libraries(campus-net PRIVATE campusnet_core)

add_executable(gerador src/gerador/gerador.cpp)
target_link_libraries(gerador PRIVATE campusnet_core)

enable_testing()

# Configuração comum dos alvos abaixo: assert ativo também em Release.
add_compile_options(-UNDEBUG)
link_libraries(campusnet_core)

add_executable(teste_aritmetica testes/teste_aritmetica.cpp)
add_test(NAME teste_aritmetica COMMAND teste_aritmetica)

add_executable(teste_union_find testes/teste_union_find.cpp)
add_test(NAME teste_union_find COMMAND teste_union_find)

add_executable(teste_header_union_find testes/teste_header_union_find.cpp)
add_test(NAME teste_header_union_find COMMAND teste_header_union_find)

add_executable(teste_merge_sort testes/teste_merge_sort.cpp)
add_test(NAME teste_merge_sort COMMAND teste_merge_sort)

add_executable(teste_inversions testes/teste_inversions.cpp)
add_test(NAME teste_inversions COMMAND teste_inversions)

add_executable(teste_schedule testes/teste_schedule.cpp)
add_test(NAME teste_schedule COMMAND teste_schedule)

add_executable(teste_heap testes/teste_heap.cpp)
add_test(NAME teste_heap COMMAND teste_heap)

add_executable(teste_influence testes/teste_influence.cpp)
add_test(NAME teste_influence COMMAND teste_influence)

add_executable(teste_communities testes/teste_communities.cpp)
add_test(NAME teste_communities COMMAND teste_communities)

add_executable(teste_actions testes/teste_actions.cpp)
add_test(NAME teste_actions COMMAND teste_actions)

add_executable(teste_benchmark testes/teste_benchmark.cpp)
add_test(NAME teste_benchmark COMMAND teste_benchmark)

add_executable(teste_grafos_campus testes/teste_grafos_campus.cpp)
add_test(NAME teste_grafos_campus COMMAND teste_grafos_campus)

add_executable(teste_componentes testes/teste_componentes.cpp)
add_test(NAME teste_componentes COMMAND teste_componentes)

add_executable(teste_bfs testes/teste_bfs.cpp)
add_test(NAME teste_bfs COMMAND teste_bfs)

add_executable(teste_dfs testes/teste_dfs.cpp)
add_test(NAME teste_dfs COMMAND teste_dfs)

add_executable(teste_lcs testes/teste_lcs.cpp)
add_test(NAME teste_lcs COMMAND teste_lcs)

add_executable(teste_generator testes/teste_generator.cpp)
add_test(NAME teste_generator COMMAND teste_generator)

# Todos os testes podem usar caminhos relativos à raiz do projeto.
get_property(TESTES DIRECTORY PROPERTY TESTS)
set_tests_properties(${TESTES}
  PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
