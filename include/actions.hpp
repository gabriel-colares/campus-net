// actions.hpp
// Opções 4, 5, 7 e 8 do menu: carregam os arquivos de dataDir, executam o RF e
// conversam com o usuário pelos fluxos in/out (assim também podem ser testadas).
// Autor: Eduardo Bandeira

#ifndef ACTIONS_HPP
#define ACTIONS_HPP

#include <istream>
#include <ostream>
#include <string>

// RF4: evolução mensal das comunidades e consultas "x e y estão juntos?".
void RunCommunities(std::istream& in, std::ostream& out, const std::string& dataDir);

// RF5: Top-K mais influentes, novo seguidor e ranking completo.
void RunInfluence(std::istream& in, std::ostream& out, const std::string& dataDir);

// RF7: agenda máxima de eventos sem sobreposição.
void RunSchedule(std::ostream& out, const std::string& dataDir);

// RF8: inversões entre os rankings de dois alunos.
void RunRankings(std::istream& in, std::ostream& out, const std::string& dataDir);

#endif
