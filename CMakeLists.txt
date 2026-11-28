cmake_minimum_required(VERSION 3.21)
project(CampusNet VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra)

add_library(campusnet_core STATIC
  src/aritmetica.cpp
  src/arquivo.cpp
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

enable_testing()

add_executable(teste_aritmetica tests/teste_aritmetica.cpp)
target_link_libraries(teste_aritmetica PRIVATE campusnet_core)
target_compile_options(teste_aritmetica PRIVATE -UNDEBUG)
add_test(NAME teste_aritmetica COMMAND teste_aritmetica)
