// loaders.hpp
// Leitura e validação dos arquivos usados pelo RF4, RF5, RF7 e RF8:
// alunos.txt (quantidade e nomes), relacoes.txt, eventos.txt e rankings.txt.
// Arquivo malformado é recusado com uma mensagem que indica o arquivo e a linha,
// sem encerrar o programa.
// Autor: Eduardo Bandeira

#ifndef LOADERS_HPP
#define LOADERS_HPP

#include <string>
#include <vector>

#include "communities.hpp"
#include "schedule.hpp"

// Linha "S seguidor seguido" de relacoes.txt.
struct Follow {
    int follower;
    int followed;
};

struct RelationsData {
    std::vector<Friendship> friendships;  // linhas "A"
    std::vector<Follow> follows;          // linhas "S"
};

// Lê só a primeira linha de alunos.txt (número de alunos n, de 0 a 10^7).
bool LoadStudentCount(const std::string& path, int& n, std::string& error);

// Lê n e as n linhas "id nome curso periodo" de alunos.txt; names[id] recebe o
// nome com '_' trocado por espaço. Id fora de 0..n-1, repetido ou faltando é erro.
// As n linhas de perfil que vêm depois não são lidas aqui (são do RF6).
// Complexidade: O(n).
bool LoadStudentNames(const std::string& path, std::vector<std::string>& names,
                      std::string& error);

// Lê relacoes.txt. Ids devem estar em 0..n-1 e datas em AAAA-MM-DD.
// Complexidade: O(m), m = número de linhas.
bool LoadRelations(const std::string& path, int n, RelationsData& data, std::string& error);

// Lê eventos.txt: primeira linha = quantidade k; depois k linhas "id inicio fim nome",
// com 0 <= inicio <= fim. Complexidade: O(k).
bool LoadEvents(const std::string& path, std::vector<Event>& events, std::string& error);

// Lê rankings.txt: linhas "aluno item item ...". rankings[aluno] fica vazio para
// quem não tem linha. Aluno repetido ou fora de 0..n-1 é erro.
bool LoadRankings(const std::string& path, int n, std::vector<std::vector<std::string>>& rankings,
                  std::string& error);

// Número de seguidores distintos de cada aluno (ignora "S x x" e linhas repetidas).
// Complexidade: O(m lg m) pela ordenação com o mergesort.
std::vector<int> CountFollowers(int n, const std::vector<Follow>& follows);

#endif
