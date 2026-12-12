#ifndef CAMPUSNET_LEITORES_HPP
#define CAMPUSNET_LEITORES_HPP

#include <string>
#include <vector>

#include "leitores/arquivo.hpp"
#include "grafos/grafo.hpp"
#include "estruturas/indice.hpp"

struct Aluno
{
  int id;
  std::string nome;
  std::string curso;
  int periodo;
  std::vector<std::string> perfil;
};

struct Amizade
{
  int aluno1;
  int aluno2;
  std::string data;
};

struct Seguimento
{
  int seguidor;
  int seguido;
};

struct Disciplina
{
  std::string codigo;
  std::string nome;
};

struct PreRequisito
{
  int requisito;
  int disciplina;
};

struct Evento
{
  int id;
  int inicio;
  int fim;
  std::string nome;
};

struct Ranking
{
  int aluno;
  std::vector<std::string> itens;
};

struct DadosCampus
{
  std::vector<Aluno> alunos;
  std::vector<Amizade> amizades;
  std::vector<Seguimento> seguidores;
  std::vector<Disciplina> disciplinas;
  std::vector<PreRequisito> preRequisitos;
  std::vector<Evento> eventos;
  std::vector<Ranking> rankings;

  // Os vértices usam os índices dos vetores de alunos e disciplinas.
  Indice<int> indicesAlunos;
  Indice<std::string> indicesDisciplinas;
  Grafo grafoAmizades;
  Grafo grafoSeguidores;
  Grafo grafoGrade;
};

void lerAlunos(Arquivo arquivo, DadosCampus &dados, Indice<int> &indices);
void lerRelacoes(Arquivo arquivo, DadosCampus &dados, const Indice<int> &indices);
void lerGrade(Arquivo arquivo, DadosCampus &dados);
void lerEventos(Arquivo arquivo, DadosCampus &dados);
void lerRankings(Arquivo arquivo, DadosCampus &dados, const Indice<int> &indices);

DadosCampus carregarDados(const std::string &pasta = "dados");

#endif
