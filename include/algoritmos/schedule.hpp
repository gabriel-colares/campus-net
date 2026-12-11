// schedule.hpp
// RF7: agenda de eventos (guloso pelo menor horário de término).
//
// Referências:
//  - Material da disciplina EDA (Prof. Emmerson Santa Rita da Silva), Google Sala
//    de Aula: Código de Huffman (postagem de 18/11/2026), exemplo de algoritmo guloso.
//    testada contra força bruta e revisada pelo autor.
// Autor: Eduardo Bandeira

#ifndef SCHEDULE_HPP
#define SCHEDULE_HPP

#include <string>
#include <vector>

// Evento no intervalo semiaberto [start, end): um evento que termina às 600
// é compatível com outro que começa às 600.
struct Event {
    int start;
    int end;
    std::string name;
};

// Devolve um conjunto máximo de eventos sem sobreposição, em ordem de término.
// Estratégia gulosa: ordena por término (no empate, pelo início; empate total
// mantém a ordem de entrada, pois o mergesort é estável) e escolhe cada evento
// que começa no término do último escolhido ou depois.
// Pré-condição: start <= end em todos os eventos (validado pelo leitor).
// Complexidade: Θ(k lg k) para ordenar + Θ(k) para escolher.
std::vector<Event> SelectMaxEvents(std::vector<Event> events);

#endif
