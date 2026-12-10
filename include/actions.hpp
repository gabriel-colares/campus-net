// actions.hpp
// Ações do menu: carregam os arquivos de dataDir, executam o RF e
// conversam com o usuário pelos fluxos in/out (assim também podem ser testadas).
// Autor: Eduardo Bandeira

#ifndef ACTIONS_HPP
#define ACTIONS_HPP

#include <istream>
#include <ostream>
#include <string>

// RF1: carrega os dados e consulta os graus de seguimento.
void consultarRede(std::istream &entrada, std::ostream &saida, const std::string &pasta);

// RF2: caminho mínimo e camada a uma distância exata na rede de amizades.
void consultarSeparacao(std::istream &entrada, std::ostream &saida, const std::string &pasta);

// RF3: ordem topológica ou ciclo e consulta de pré-requisitos por código.
void consultarGrade(std::istream &entrada, std::ostream &saida, const std::string &pasta);

// RF4: evolução mensal das comunidades e consultas "x e y estão juntos?".
void RunCommunities(std::istream& in, std::ostream& out, const std::string& dataDir);

// RF5: Top-K mais influentes, novo seguidor e ranking completo.
void RunInfluence(std::istream& in, std::ostream& out, const std::string& dataDir);

// RF6: compara dois perfis e lista os cinco alunos mais parecidos.
void consultarSimilaridade(std::istream &entrada, std::ostream &saida, const std::string &pasta);

// RF7: agenda máxima de eventos sem sobreposição.
void RunSchedule(std::ostream& out, const std::string& dataDir);

// RF8: inversões entre os rankings de dois alunos.
void RunRankings(std::istream& in, std::ostream& out, const std::string& dataDir);

#endif
