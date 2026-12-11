#ifndef CAMPUSNET_ARQUIVO_HPP
#define CAMPUSNET_ARQUIVO_HPP

#include <cstddef>
#include <fstream>
#include <string>
#include <vector>

class Arquivo
{
public:
  explicit Arquivo(const std::string &caminho);

  bool proximaLinha(std::vector<std::string> &campos);
  std::vector<std::string> registro();
  std::vector<std::string> registro(std::size_t quantidade);
  int inteiro(const std::string &campo) const;
  int quantidade(const std::string &campo) const;
  void exigirFim();
  [[noreturn]] void erro(const std::string &mensagem) const;

private:
  std::string caminho;
  std::ifstream entrada;
  std::size_t linha = 0;
};

#endif
