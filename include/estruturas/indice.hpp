#ifndef CAMPUSNET_INDICE_HPP
#define CAMPUSNET_INDICE_HPP

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

// Tabela por sondagem linear. Armazena índices não negativos; -1 indica
// ausência. Sem remoções, a primeira posição vazia encerra a busca.
// Busca e inserção têm custo esperado amortizado O(1).
template <typename Chave>
class Indice
{
public:
  int buscar(const Chave &chave) const
  {
    return tabela[posicao(chave)].valor;
  }

  bool inserir(const Chave &chave, int valor)
  {
    auto pos = posicao(chave);
    if (tabela[pos].valor != -1)
    {
      return false;
    }
    if (usados == tabela.size() / 2)
    {
      auto antiga = std::move(tabela);
      tabela = std::vector<Entrada>(antiga.size() * 2);
      for (auto &entrada : antiga)
      {
        if (entrada.valor != -1)
        {
          tabela[posicao(entrada.chave)] = std::move(entrada);
        }
      }
      pos = posicao(chave);
    }
    tabela[pos] = {chave, valor};
    ++usados;
    return true;
  }

private:
  struct Entrada
  {
    Chave chave{};
    int valor = -1;
  };

  std::vector<Entrada> tabela = std::vector<Entrada>(16);
  std::size_t usados = 0;

  std::size_t posicao(const Chave &chave) const
  {
    auto pos = std::hash<Chave>{}(chave) % tabela.size();
    while (tabela[pos].valor != -1 && tabela[pos].chave != chave)
    {
      pos = (pos + 1) % tabela.size();
    }
    return pos;
  }
};

#endif
