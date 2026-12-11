// actions.hpp
// Ações do menu: carregam os arquivos de dataDir, executam o RF e
// conversam com o usuário pelos fluxos in/out (assim também podem ser testadas).
// Autor: Eduardo Bandeira

#ifndef ACTIONS_HPP
#define ACTIONS_HPP

#include <iostream>
#include <string>

// RF1: carrega os dados e consulta os graus de seguimento.
void consultarRede(const std::string &pasta,
                   std::istream &entrada = std::cin, std::ostream &saida = std::cout);

// RF2: caminho mínimo e camada a uma distância exata na rede de amizades.
void consultarSeparacao(const std::string &pasta,
                        std::istream &entrada = std::cin, std::ostream &saida = std::cout);

// RF3: ordem topológica ou ciclo e consulta de pré-requisitos por código.
void consultarGrade(const std::string &pasta,
                    std::istream &entrada = std::cin, std::ostream &saida = std::cout);

// RF4: evolução mensal das comunidades e consultas "x e y estão juntos?".
void RunCommunities(const std::string &dataDir,
                    std::istream &in = std::cin, std::ostream &out = std::cout);

// RF5: Top-K mais influentes, novo seguidor e ranking completo.
void RunInfluence(const std::string &dataDir,
                  std::istream &in = std::cin, std::ostream &out = std::cout);

// RF6: compara dois perfis e lista os cinco alunos mais parecidos.
void consultarSimilaridade(const std::string &pasta,
                           std::istream &entrada = std::cin, std::ostream &saida = std::cout);

// RF7: agenda máxima de eventos sem sobreposição.
void RunSchedule(const std::string &dataDir, std::ostream &out = std::cout);

// RF8: inversões entre os rankings de dois alunos.
void RunRankings(const std::string &dataDir,
                 std::istream &in = std::cin, std::ostream &out = std::cout);

#endif
