#include "acoes/comum.hpp"

#include <sstream>
#include <stdexcept>

#include "leitores/leitores.hpp"

// Mostra o prompt e lê uma linha. Devolve false se a entrada terminar.
bool AskLine(std::istream& in, std::ostream& out, const std::string& prompt, std::string& line) {
    out << prompt;
    if (!std::getline(in, line)) {
        out << '\n';
        return false;
    }
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return true;
}

// Lê exatamente dois inteiros da linha.
static bool ParseTwoInts(const std::string& line, int& a, int& b) {
    std::istringstream s(line);
    std::string extra;
    return static_cast<bool>(s >> a >> b) && !(s >> extra);
}

bool ParseOneInt(const std::string& line, int& a) {
    std::istringstream s(line);
    std::string extra;
    return static_cast<bool>(s >> a) && !(s >> extra);
}

// Carrega os cinco arquivos com o leitor do projeto (leitores.hpp), o mesmo da
// opção 1. Os alunos ficam nos índices 0..n-1 de dados.alunos, na ordem do arquivo;
// o id original de cada um é dados.alunos[i].id. Erro de leitura vira mensagem.
bool LoadCampus(std::ostream& out, const std::string& dataDir, DadosCampus& dados,
                bool needStudents) {
    try {
        dados = carregarDados(dataDir);
    } catch (const std::runtime_error& error) {
        out << "Erro ao carregar dados: " << error.what() << '\n';
        return false;
    }
    if (needStudents && dados.alunos.empty()) {
        out << "Não há alunos cadastrados em alunos.txt.\n";
        return false;
    }
    return true;
}

// "Gabriel Soares Colares (105)": nome do aluno (com '_' trocado por espaço)
// seguido do id original.
std::string Student(const DadosCampus& dados, int index) {
    std::string name = dados.alunos[index].nome;
    for (char& c : name) {
        if (c == '_') c = ' ';
    }
    return name + " (" + std::to_string(dados.alunos[index].id) + ")";
}

// Lê dois ids originais da linha e devolve os índices internos dos dois alunos.
bool ReadTwoStudents(const DadosCampus& dados, const std::string& line, int& a, int& b) {
    int idA, idB;
    if (!ParseTwoInts(line, idA, idB)) return false;
    a = dados.indicesAlunos.buscar(idA);
    b = dados.indicesAlunos.buscar(idB);
    return a != -1 && b != -1;
}

// "1 comunidade", "2 comunidades".
std::string Count(int value, const std::string& singular, const std::string& plural) {
    return std::to_string(value) + " " + (value == 1 ? singular : plural);
}

std::string TwoDigits(int value) {
    return (value < 10 ? "0" : "") + std::to_string(value);
}
