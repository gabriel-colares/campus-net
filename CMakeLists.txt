cmake_minimum_required(VERSION 3.21)
project(CampusNet VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra)

add_library(campusnet_core STATIC
  src/aritmetica.cpp
  src/inversions.cpp
  src/schedule.cpp
  src/influence.cpp
  src/communities.cpp
  src/acoes/agenda.cpp
  src/acoes/comum.cpp
  src/acoes/comunidades.cpp
  src/acoes/grade.cpp
  src/acoes/influencia.cpp
  src/acoes/perfis.cpp
  src/acoes/rankings.cpp
  src/acoes/rede.cpp
  src/acoes/separacao.cpp
  src/benchmark.cpp
  src/benchmark_lcs.cpp
  src/generator.cpp
  src/geracao.cpp
  src/arquivo.cpp
  src/grafo.cpp
  src/bfs.cpp
  src/dfs.cpp
  src/lcs.cpp
  src/componentes.cpp
  src/leitores.cpp
  src/leitores/alunos.cpp
  src/leitores/relacoes.cpp
  src/leitores/grade.cpp
  src/leitores/eventos.cpp
  src/leitores/rankings.cpp
)
target_include_directories(campusnet_core PUBLIC include)

add_executable(CampusNet
  src/main.cpp
  src/menu.cpp
)
target_link_libraries(CampusNet PRIVATE campusnet_core)

add_executable(gerador src/gerador.cpp)
target_link_libraries(gerador PRIVATE campusnet_core)

enable_testing()

add_executable(teste_aritmetica testes/teste_aritmetica.cpp)
target_link_libraries(teste_aritmetica PRIVATE campusnet_core)
target_compile_options(teste_aritmetica PRIVATE -UNDEBUG)
add_test(NAME teste_aritmetica COMMAND teste_aritmetica)

add_executable(teste_union_find testes/teste_union_find.cpp)
target_link_libraries(teste_union_find PRIVATE campusnet_core)
target_compile_options(teste_union_find PRIVATE -UNDEBUG)
add_test(NAME teste_union_find COMMAND teste_union_find)

add_executable(teste_header_union_find testes/teste_header_union_find.cpp)
target_link_libraries(teste_header_union_find PRIVATE campusnet_core)
target_compile_options(teste_header_union_find PRIVATE -UNDEBUG)
add_test(NAME teste_header_union_find COMMAND teste_header_union_find)

add_executable(teste_merge_sort testes/teste_merge_sort.cpp)
target_link_libraries(teste_merge_sort PRIVATE campusnet_core)
target_compile_options(teste_merge_sort PRIVATE -UNDEBUG)
add_test(NAME teste_merge_sort COMMAND teste_merge_sort)

add_executable(teste_inversions testes/teste_inversions.cpp)
target_link_libraries(teste_inversions PRIVATE campusnet_core)
target_compile_options(teste_inversions PRIVATE -UNDEBUG)
add_test(NAME teste_inversions COMMAND teste_inversions)

add_executable(teste_schedule testes/teste_schedule.cpp)
target_link_libraries(teste_schedule PRIVATE campusnet_core)
target_compile_options(teste_schedule PRIVATE -UNDEBUG)
add_test(NAME teste_schedule COMMAND teste_schedule)

add_executable(teste_heap testes/teste_heap.cpp)
target_link_libraries(teste_heap PRIVATE campusnet_core)
target_compile_options(teste_heap PRIVATE -UNDEBUG)
add_test(NAME teste_heap COMMAND teste_heap)

add_executable(teste_influence testes/teste_influence.cpp)
target_link_libraries(teste_influence PRIVATE campusnet_core)
target_compile_options(teste_influence PRIVATE -UNDEBUG)
add_test(NAME teste_influence COMMAND teste_influence)

add_executable(teste_communities testes/teste_communities.cpp)
target_link_libraries(teste_communities PRIVATE campusnet_core)
target_compile_options(teste_communities PRIVATE -UNDEBUG)
add_test(NAME teste_communities COMMAND teste_communities)

add_executable(teste_actions testes/teste_actions.cpp)
target_link_libraries(teste_actions PRIVATE campusnet_core)
target_compile_options(teste_actions PRIVATE -UNDEBUG)
target_compile_definitions(teste_actions PRIVATE CAMPUSNET_DATA_DIR="${CMAKE_SOURCE_DIR}/dados")
add_test(NAME teste_actions COMMAND teste_actions)

add_executable(teste_benchmark testes/teste_benchmark.cpp)
target_link_libraries(teste_benchmark PRIVATE campusnet_core)
target_compile_options(teste_benchmark PRIVATE -UNDEBUG)
add_test(NAME teste_benchmark COMMAND teste_benchmark)

add_executable(teste_grafos_campus testes/teste_grafos_campus.cpp)
target_link_libraries(teste_grafos_campus PRIVATE campusnet_core)
target_compile_options(teste_grafos_campus PRIVATE -UNDEBUG)
add_test(NAME teste_grafos_campus COMMAND teste_grafos_campus
  WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(teste_componentes testes/teste_componentes.cpp)
target_link_libraries(teste_componentes PRIVATE campusnet_core)
target_compile_options(teste_componentes PRIVATE -UNDEBUG)
add_test(NAME teste_componentes COMMAND teste_componentes)

add_executable(teste_bfs testes/teste_bfs.cpp)
target_link_libraries(teste_bfs PRIVATE campusnet_core)
target_compile_options(teste_bfs PRIVATE -UNDEBUG)
add_test(NAME teste_bfs COMMAND teste_bfs WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(teste_dfs testes/teste_dfs.cpp)
target_link_libraries(teste_dfs PRIVATE campusnet_core)
target_compile_options(teste_dfs PRIVATE -UNDEBUG)
add_test(NAME teste_dfs COMMAND teste_dfs WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(teste_lcs testes/teste_lcs.cpp)
target_link_libraries(teste_lcs PRIVATE campusnet_core)
target_compile_options(teste_lcs PRIVATE -UNDEBUG)
add_test(NAME teste_lcs COMMAND teste_lcs WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(teste_generator testes/teste_generator.cpp)
target_link_libraries(teste_generator PRIVATE campusnet_core)
target_compile_options(teste_generator PRIVATE -UNDEBUG)
add_test(NAME teste_generator COMMAND teste_generator)
