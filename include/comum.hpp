#ifndef CAMPUSNET_ACOES_COMUM_HPP
#define CAMPUSNET_ACOES_COMUM_HPP

#include <istream>
#include <ostream>
#include <string>

struct DadosCampus;

bool AskLine(std::istream &in, std::ostream &out, const std::string &prompt, std::string &line);
bool ParseOneInt(const std::string &line, int &a);
bool LoadCampus(std::ostream &out, const std::string &dataDir, DadosCampus &dados,
                bool needStudents = true);
std::string Student(const DadosCampus &dados, int index);
bool ReadTwoStudents(const DadosCampus &dados, const std::string &line, int &a, int &b);
std::string Count(int value, const std::string &singular, const std::string &plural);
std::string TwoDigits(int value);

#endif
