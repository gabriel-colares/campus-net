#include "leitores/arquivo.hpp"

#include <charconv>
#include <sstream>
#include <stdexcept>
#include <utility>

Arquivo::Arquivo(const std::string &caminho) : caminho(caminho), entrada(caminho)
{
  if (!entrada)
  {
    throw std::runtime_error(caminho + ": não foi possível abrir o arquivo");
  }
}

bool Arquivo::proximaLinha(std::vector<std::string> &campos)
{
  ++linha;
  std::string texto;
  if (!std::getline(entrada, texto))
  {
    if (entrada.bad() || !entrada.eof())
    {
      erro("falha de leitura");
    }
    return false;
  }

  campos.clear();
  std::istringstream registro(texto);
  std::string campo;
  while (registro >> campo)
  {
    campos.push_back(std::move(campo));
  }
  return true;
}

std::vector<std::string> Arquivo::registro()
{
  std::vector<std::string> campos;
  if (!proximaLinha(campos))
  {
    erro("fim inesperado do arquivo");
  }
  return campos;
}

std::vector<std::string> Arquivo::registro(std::size_t quantidade)
{
  std::vector<std::string> campos = registro();
  if (campos.size() != quantidade)
  {
    erro("esperados " + std::to_string(quantidade) + " campos");
  }
  return campos;
}

int Arquivo::inteiro(const std::string &campo) const
{
  int valor;
  const char *fim = campo.data() + campo.size();
  const auto resultado = std::from_chars(campo.data(), fim, valor);
  if (resultado.ec != std::errc{} || resultado.ptr != fim)
  {
    erro("número inteiro inválido: " + campo);
  }
  return valor;
}

int Arquivo::quantidade(const std::string &campo) const
{
  const int valor = inteiro(campo);
  if (valor < 0)
  {
    erro("quantidade negativa");
  }
  return valor;
}

void Arquivo::exigirFim()
{
  std::vector<std::string> campos;
  while (proximaLinha(campos))
  {
    if (!campos.empty())
    {
      erro("registro após a quantidade declarada");
    }
  }
}

void Arquivo::erro(const std::string &mensagem) const
{
  throw std::runtime_error(caminho + ":" + std::to_string(linha) + ": " + mensagem);
}
