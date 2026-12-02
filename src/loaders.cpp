// loaders.cpp
// Ver loaders.hpp.
// Autor: Eduardo Bandeira

#include "loaders.hpp"

#include <climits>
#include <fstream>
#include <sstream>

#include "merge_sort.hpp"

namespace {

// Maior número de alunos aceito: evita alocar memória demais com um alunos.txt
// corrompido (o enunciado pede testes com pelo menos 10^5 alunos).
const int kMaxStudents = 10000000;

// Converte o texto inteiro em int (sem letras, sem estourar o int). Aceita "-".
bool ParseInt(const std::string& text, int& value) {
    if (text.empty() || text.size() > 10) {
        return false;
    }
    std::size_t i = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        i = 1;
        if (text.size() == 1) return false;
    }
    long long result = 0;
    for (; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') return false;
        result = result * 10 + (text[i] - '0');
        if (result > INT_MAX) return false;
    }
    value = static_cast<int>(negative ? -result : result);
    return true;
}

std::string Where(const std::string& path, int line) {
    return path + ", linha " + std::to_string(line) + ": ";
}

// Remove o '\r' final de arquivos salvos no Windows.
void TrimCarriageReturn(std::string& line) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
}

std::vector<std::string> Tokens(const std::string& line) {
    std::istringstream in(line);
    std::vector<std::string> tokens;
    std::string token;
    while (in >> token) tokens.push_back(token);
    return tokens;
}

bool ValidId(int id, int n) { return id >= 0 && id < n; }

// Lê a primeira linha não vazia de file como o número de alunos.
bool ReadStudentCount(std::ifstream& file, const std::string& path, int& lineNumber, int& n,
                      std::string& error) {
    std::string line;
    while (std::getline(file, line)) {
        ++lineNumber;
        TrimCarriageReturn(line);
        std::vector<std::string> t = Tokens(line);
        if (t.empty()) continue;
        int value;
        if (t.size() != 1 || !ParseInt(t[0], value) || value < 0) {
            error = Where(path, lineNumber) + "esperado o número de alunos";
            return false;
        }
        if (value > kMaxStudents) {
            error = Where(path, lineNumber) + "número de alunos acima do limite (" +
                    std::to_string(kMaxStudents) + ")";
            return false;
        }
        n = value;
        return true;
    }
    error = path + " está vazio";
    return false;
}

}  // namespace

bool LoadStudentCount(const std::string& path, int& n, std::string& error) {
    std::ifstream file(path);
    if (!file) {
        error = "não foi possível abrir " + path;
        return false;
    }
    int lineNumber = 0;
    return ReadStudentCount(file, path, lineNumber, n, error);
}

bool LoadStudentNames(const std::string& path, std::vector<std::string>& names,
                      std::string& error) {
    std::ifstream file(path);
    if (!file) {
        error = "não foi possível abrir " + path;
        return false;
    }
    int lineNumber = 0, n = 0;
    if (!ReadStudentCount(file, path, lineNumber, n, error)) return false;

    std::vector<std::string> result(n);
    std::vector<bool> seen(n, false);
    int read = 0;
    std::string line;
    while (read < n && std::getline(file, line)) {
        ++lineNumber;
        TrimCarriageReturn(line);
        std::vector<std::string> t = Tokens(line);
        if (t.empty()) continue;
        int id, period;
        if (t.size() != 4 || !ParseInt(t[0], id) || !ParseInt(t[3], period)) {
            error = Where(path, lineNumber) + "esperado \"id nome curso periodo\"";
            return false;
        }
        if (!ValidId(id, n)) {
            error = Where(path, lineNumber) + "aluno fora do intervalo 0.." + std::to_string(n - 1);
            return false;
        }
        if (seen[id]) {
            error = Where(path, lineNumber) + "aluno " + std::to_string(id) + " repetido";
            return false;
        }
        seen[id] = true;
        std::string name = t[1];
        for (char& c : name) {
            if (c == '_') c = ' ';
        }
        result[id] = name;
        ++read;
    }
    if (read < n) {
        error = path + ": a primeira linha indica " + std::to_string(n) + " alunos, mas há " +
                std::to_string(read);
        return false;
    }
    names = result;
    return true;
}

bool LoadRelations(const std::string& path, int n, RelationsData& data, std::string& error) {
    std::ifstream file(path);
    if (!file) {
        error = "não foi possível abrir " + path;
        return false;
    }
    RelationsData result;
    std::string line;
    int lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        TrimCarriageReturn(line);
        std::vector<std::string> t = Tokens(line);
        if (t.empty()) continue;
        int a, b;
        if (t[0] == "A") {
            Friendship f;
            if (t.size() != 4 || !ParseInt(t[1], a) || !ParseInt(t[2], b)) {
                error = Where(path, lineNumber) + "esperado \"A x y AAAA-MM-DD\"";
                return false;
            }
            if (!ParseDate(t[3], f.year, f.month, f.day)) {
                error = Where(path, lineNumber) + "data inválida \"" + t[3] + "\"";
                return false;
            }
            if (!ValidId(a, n) || !ValidId(b, n)) {
                error = Where(path, lineNumber) + "aluno fora do intervalo 0.." + std::to_string(n - 1);
                return false;
            }
            f.a = a;
            f.b = b;
            result.friendships.push_back(f);
        } else if (t[0] == "S") {
            if (t.size() != 3 || !ParseInt(t[1], a) || !ParseInt(t[2], b)) {
                error = Where(path, lineNumber) + "esperado \"S x y\"";
                return false;
            }
            if (!ValidId(a, n) || !ValidId(b, n)) {
                error = Where(path, lineNumber) + "aluno fora do intervalo 0.." + std::to_string(n - 1);
                return false;
            }
            result.follows.push_back({a, b});
        } else {
            error = Where(path, lineNumber) + "tipo de relação desconhecido \"" + t[0] + "\"";
            return false;
        }
    }
    data = result;
    return true;
}

bool LoadEvents(const std::string& path, std::vector<Event>& events, std::string& error) {
    std::ifstream file(path);
    if (!file) {
        error = "não foi possível abrir " + path;
        return false;
    }
    std::vector<Event> result;
    std::string line;
    int lineNumber = 0, expected = -1;
    while (std::getline(file, line)) {
        ++lineNumber;
        TrimCarriageReturn(line);
        std::vector<std::string> t = Tokens(line);
        if (t.empty()) continue;
        if (expected < 0) {
            if (t.size() != 1 || !ParseInt(t[0], expected) || expected < 0) {
                error = Where(path, lineNumber) + "esperada a quantidade de eventos";
                return false;
            }
            continue;
        }
        int id, start, end;
        if (t.size() < 4 || !ParseInt(t[0], id) || !ParseInt(t[1], start) || !ParseInt(t[2], end)) {
            error = Where(path, lineNumber) + "esperado \"id inicio fim nome\"";
            return false;
        }
        if (start < 0 || start > end) {
            error = Where(path, lineNumber) + "horário inválido (início deve ser <= fim)";
            return false;
        }
        std::string name = t[3];
        for (std::size_t i = 4; i < t.size(); ++i) name += " " + t[i];
        result.push_back({start, end, name});
    }
    if (expected < 0) {
        error = path + " está vazio";
        return false;
    }
    if (static_cast<int>(result.size()) != expected) {
        error = path + ": a primeira linha indica " + std::to_string(expected) + " eventos, mas há " +
                std::to_string(result.size());
        return false;
    }
    events = result;
    return true;
}

bool LoadRankings(const std::string& path, int n, std::vector<std::vector<std::string>>& rankings,
                  std::string& error) {
    std::ifstream file(path);
    if (!file) {
        error = "não foi possível abrir " + path;
        return false;
    }
    std::vector<std::vector<std::string>> result(n);
    std::vector<bool> seen(n, false);
    std::string line;
    int lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        TrimCarriageReturn(line);
        std::vector<std::string> t = Tokens(line);
        if (t.empty()) continue;
        int student;
        if (!ParseInt(t[0], student) || !ValidId(student, n)) {
            error = Where(path, lineNumber) + "aluno inválido \"" + t[0] + "\"";
            return false;
        }
        if (seen[student]) {
            error = Where(path, lineNumber) + "aluno " + t[0] + " aparece mais de uma vez";
            return false;
        }
        seen[student] = true;
        result[student].assign(t.begin() + 1, t.end());
    }
    rankings = result;
    return true;
}

std::vector<int> CountFollowers(int n, const std::vector<Follow>& follows) {
    std::vector<long long> keys;
    keys.reserve(follows.size());
    for (const Follow& f : follows) {
        if (f.follower != f.followed) {
            keys.push_back(1LL * f.followed * n + f.follower);
        }
    }
    MergeSort(keys);
    std::vector<int> count(n, 0);
    for (std::size_t i = 0; i < keys.size(); ++i) {
        if (i == 0 || keys[i] != keys[i - 1]) {
            ++count[static_cast<int>(keys[i] / n)];
        }
    }
    return count;
}
