// benchmark.hpp
// RF9 (parte do Eduardo): experimentos E1, E2 e E4 da seção 5 do enunciado.
// O E3 (LCS) usa o mesmo protocolo e grava no mesmo CSV.
//
// Regras de medição do enunciado (seção 5):
//  - std::chrono::steady_clock, compilando com -O2;
//  - pelo menos 6 tamanhos, crescendo geometricamente;
//  - cada ponto = média de pelo menos 5 execuções, com desvio;
//  - razão tempo / f(n), que deve tender a uma constante se a teoria estiver certa.
//
// Referências:
//  - Enunciado do Projeto B, seção 5 (protocolo de medição).
//  - CLRS 3ª ed.: cap. 6 (heap), seção 21.3 (heurísticas de union-find),
//    problema 2-4 (inversões).
//  - Desvio padrão amostral (divisor r - 1).
// Implementação escrita com auxílio de IA (Claude, Anthropic); revisada pelo autor.
// Autor: Eduardo Bandeira

#ifndef BENCHMARK_HPP
#define BENCHMARK_HPP

#include <chrono>
#include <ostream>
#include <string>
#include <vector>

// Resultado de um ponto do gráfico: média e desvio padrão, em milissegundos.
struct Measurement {
    double meanMs;
    double stdDevMs;
};

// Média e desvio padrão amostral de samples (em ms).
// samples vazio devolve {0, 0}; com 1 amostra o desvio é 0. Complexidade: Θ(r).
Measurement Summarize(const std::vector<double>& samples);

// Mede work() repetitions vezes. Antes de cada execução, prepare() monta a
// entrada, fora do tempo medido. Uma execução extra, não medida, aquece a cache.
template <typename Prepare, typename Work>
Measurement Measure(int repetitions, Prepare prepare, Work work) {
    prepare();
    work();  // aquecimento: não entra na média
    std::vector<double> samples;
    for (int r = 0; r < repetitions; ++r) {
        prepare();
        auto start = std::chrono::steady_clock::now();
        work();
        auto end = std::chrono::steady_clock::now();
        samples.push_back(std::chrono::duration<double, std::milli>(end - start).count());
    }
    return Summarize(samples);
}

// Cabeçalho do CSV: experimento,algoritmo,n,k,repeticoes,media_ms,desvio_ms,f_n,razao_ns,semente
void WriteCsvHeader(std::ostream& csv);

// Uma linha do CSV. razao_ns = média em nanossegundos / fn; seed = semente do gerador
// aleatório (std::mt19937) que montou as entradas, para repetir a medição.
void WriteCsvRow(std::ostream& csv, const std::string& experiment,
                 const std::string& algorithm, long long n, long long k,
                 int repetitions, const Measurement& m, double fn, unsigned seed);

// E1: Top-K com min-heap de tamanho K × heapsort completo, com n fixo e K variando.
// Mede o Top-K com seguidores aleatórios e no pior caso (seguidores crescentes:
// todo aluno entra no heap). f(n) = n lg K para o Top-K e n lg n para o heapsort.
void RunE1(std::ostream& csv, std::ostream& log, int n,
           const std::vector<int>& kValues, int repetitions);

// E2: union-find ingênuo × só rank × rank + compressão, em m = 2n operações.
// Duas cargas: "corrente" (uniões u(i, i+1) seguidas de n buscas aleatórias,
// pior caso do ingênuo) e "aleatoria" (n uniões e n consultas entre pares aleatórios).
// f(n) = n² (ingênuo na corrente), m lg n (só rank), m (rank + compressão, α(n) <= 4).
void RunE2(std::ostream& csv, std::ostream& log,
           const std::vector<int>& sizes, int repetitions);

// E3: LCS recursiva e com tabela para perfis disjuntos de n palavras cada.
// Normaliza pelo número de chamadas recursivas e por n², respectivamente.
void executarE3(std::ostream &csv, std::ostream &saida, const std::vector<int> &tamanhos, int repeticoes, unsigned sementeBase);

// E4: inversões por mergesort × força bruta, em permutações aleatórias.
// f(n) = n lg n (mergesort) e n² (força bruta).
void RunE4(std::ostream& csv, std::ostream& log,
           const std::vector<int>& sizes, int repetitions);

// Roda E1 a E4 com os tamanhos do relatório e grava em csvPath.
// Devolve false (com mensagem em log) se não conseguir criar o arquivo.
bool RunBenchmark(const std::string& csvPath, std::ostream& log);

#endif
