// Testes do benchmark (RF9, experimentos E1 a E4).
// Usa tamanhos pequenos: aqui só se confere o formato do CSV e as contas,
// não os tempos.
#include "benchmark/benchmark.hpp"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <sstream>
#include <string>

// Número de linhas de um texto.
static int Lines(const std::string& s) {
    int count = 0;
    for (char c : s) count += (c == '\n');
    return count;
}

static bool Has(const std::string& s, const std::string& part) {
    return s.find(part) != std::string::npos;
}

int main() {
    // 1. Média e desvio padrão amostral: {1, 2, 3} tem média 2 e desvio 1.
    Measurement m = Summarize({1.0, 2.0, 3.0});
    assert(std::fabs(m.meanMs - 2.0) < 1e-12 && std::fabs(m.stdDevMs - 1.0) < 1e-12);
    Measurement one = Summarize({5.0});
    assert(one.meanMs == 5.0 && one.stdDevMs == 0.0);
    Measurement none = Summarize({});
    assert(none.meanMs == 0.0 && none.stdDevMs == 0.0);

    // 2. Measure chama prepare antes de cada execução (5 medidas + 1 aquecimento).
    int prepared = 0, worked = 0;
    Measure(5, [&] { ++prepared; }, [&] { ++worked; });
    assert(prepared == 6 && worked == 6);

    // 3. Linha do CSV: razão = média em ns / f(n). 2 ms = 2·10^6 ns; f(n) = 1000.
    std::ostringstream row;
    WriteCsvRow(row, "E4", "mergesort", 100, 0, 5, Measurement{2.0, 0.5}, 1000.0, 2126);
    assert(row.str() == "E4,mergesort,100,0,5,2,0.5,1000,2000,2126\n");

    // 4. Cada experimento grava uma linha por algoritmo e por tamanho.
    std::ostringstream csv, log;
    WriteCsvHeader(csv);
    RunE1(csv, log, 200, {4, 16, 64}, 2);   // 3 valores de K × 3 algoritmos
    RunE2(csv, log, {50, 100}, 2);          // 2 tamanhos × 3 modos × 2 cargas
    executarE3(csv, log, {2, 3}, 2, 2026);  // 2 tamanhos × 2 algoritmos
    RunE4(csv, log, {50, 100}, 2);          // 2 tamanhos × 2 algoritmos
    std::string s = csv.str();
    assert(Has(s, "experimento,algoritmo,n,k,repeticoes,media_ms,desvio_ms,f_n,razao_ns,semente\n"));
    assert(Lines(s) == 1 + 9 + 12 + 4 + 4);
    assert(Has(s, "E1,topk_heap_pior_caso,200,16,2,") && Has(s, "E1,heapsort_completo,200,64,2,"));
    assert(Has(s, "E2,ingenuo_corrente,100,0,2,") && Has(s, "E2,rank_compressao_aleatoria,50,0,2,"));
    assert(Has(s, "E3,lcs_recursiva,2,0,2,") && Has(s, "E3,lcs_pd,3,0,2,"));
    assert(Has(s, "E4,forca_bruta,100,0,2,"));
    // A semente de cada linha: 2026 no E1; 2026 + n no E2 e no E4.
    assert(Has(s, ",2026\n") && Has(s, ",2076\n") && Has(s, ",2126\n"));

    std::puts("teste_benchmark: OK");
    return 0;
}
