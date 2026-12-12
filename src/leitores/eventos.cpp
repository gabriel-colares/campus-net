#include "leitores/leitores.hpp"

#include <utility>

#include "leitores/arquivo.hpp"
#include "estruturas/indice.hpp"

// Cada evento inserido tem ID único e um intervalo válido.
// Tempo esperado linear no arquivo; espaço auxiliar O(k).
void lerEventos(Arquivo arquivo, DadosCampus &dados)
{
  const int quantidade = arquivo.quantidade(arquivo.registro(1)[0]);
  Indice<int> ids;
  for (int i = 0; i < quantidade; ++i)
  {
    const std::vector<std::string> campos = arquivo.registro(4);
    Evento evento;
    evento.id = arquivo.inteiro(campos[0]);
    evento.inicio = arquivo.inteiro(campos[1]);
    evento.fim = arquivo.inteiro(campos[2]);
    evento.nome = campos[3];

    if (evento.inicio < 0 || evento.fim < evento.inicio || evento.fim > 1440)
    {
      arquivo.erro("horário inválido: esperado 0 <= início <= fim <= 1440");
    }
    if (!ids.inserir(evento.id, i))
    {
      arquivo.erro("ID de evento repetido: " + campos[0]);
    }
    dados.eventos.push_back(std::move(evento));
  }
  arquivo.exigirFim();
}
