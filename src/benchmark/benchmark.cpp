// benchmark.cpp
// RF9 (parte do Eduardo): experimentos E1, E2 e E4. Ver benchmark.hpp.
// Autor: Eduardo Bandeira

#include "benchmark/benchmark.hpp"

#include <cmath>
#include <fstream>
#include <random>

#include "algoritmos/influence.hpp"
#include "algoritmos/inversions.hpp"
#include "estruturas/union_find.hpp"

namespace {

// Semente fixa: rodar de novo gera as mesmas entradas (resultados reproduzíveis).
const unsigned kSeed = 2026;

// Guarda um valor de cada execução para o compilador não descartar o trabalho medido.
volatile long long sink = 0;

std::vector<int> RandomPermutation(int n, std::mt19937& rng) {
    std::vector<int> v(n);
    for (int i = 0; i < n; ++i) v[i] = i;
    for (int i = n - 1; i > 0; --i) {
        std::uniform_int_distribution<int> pick(0, i);
        int j = pick(rng);
        int tmp = v[i];
        v[i] = v[j];
        v[j] = tmp;
    }
    return v;
}

std::vector<int> RandomValues(int count, int maxValue, std::mt19937& rng) {
    std::uniform_int_distribution<int> pick(0, maxValue);
    std::vector<int> v(count);
    for (int i = 0; i < count; ++i) v[i] = pick(rng);
    return v;
}

void Report(std::ostream& log, const std::string& experiment, const std::string& algorithm,
            long long n, long long k, const Measurement& m) {
    log << experiment << "  " << algorithm << "  n=" << n;
    if (k > 0) log << "  K=" << k;
    log << "  media=" << m.meanMs << " ms  desvio=" << m.stdDevMs << " ms\n";
}

const char* ModeName(UnionFindMode mode) {
    switch (mode) {
        case UnionFindMode::Naive: return "ingenuo";
        case UnionFindMode::ByRank: return "rank";
        default: return "rank_compressao";
    }
}

// f(n) usado na razão de cada modo do union-find, com m = 2n operações.
double UnionFindCost(UnionFindMode mode, int n) {
    double m = 2.0 * n;
    switch (mode) {
        case UnionFindMode::Naive: return static_cast<double>(n) * n;  // O(m·n)
        case UnionFindMode::ByRank: return m * std::log2(n);            // O(m lg n)
        default: return m;                                              // O(m α(n))
    }
}

}  // namespace

Measurement Summarize(const std::vector<double>& samples) {
    if (samples.empty()) return {0.0, 0.0};
    double sum = 0.0;
    for (double s : samples) sum += s;
    double mean = sum / samples.size();
    if (samples.size() == 1) return {mean, 0.0};
    double squares = 0.0;
    for (double s : samples) squares += (s - mean) * (s - mean);
    return {mean, std::sqrt(squares / (samples.size() - 1))};
}

void WriteCsvHeader(std::ostream& csv) {
    csv << "experimento,algoritmo,n,k,repeticoes,media_ms,desvio_ms,f_n,razao_ns,semente\n";
}

void WriteCsvRow(std::ostream& csv, const std::string& experiment,
                 const std::string& algorithm, long long n, long long k,
                 int repetitions, const Measurement& m, double fn, unsigned seed) {
    double ratio = fn > 0 ? (m.meanMs * 1e6) / fn : 0.0;  // ms -> ns
    csv << experiment << ',' << algorithm << ',' << n << ',' << k << ',' << repetitions
        << ',' << m.meanMs << ',' << m.stdDevMs << ',' << fn << ',' << ratio << ',' << seed
        << '\n';
}

void RunE1(std::ostream& csv, std::ostream& log, int n,
           const std::vector<int>& kValues, int repetitions) {
    std::mt19937 rng(kSeed);
    std::vector<int> randomFollowers = RandomValues(n, n, rng);
    std::vector<int> increasing(n);  // pior caso: cada aluno é melhor que todos os anteriores
    for (int i = 0; i < n; ++i) increasing[i] = i;
    auto nothing = [] {};

    for (int k : kValues) {
        double lgK = std::log2(k > 1 ? k : 2);
        double lgN = std::log2(n > 1 ? n : 2);

        Measurement m = Measure(repetitions, nothing,
                                [&] { sink = sink + TopK(randomFollowers, k).size(); });
        WriteCsvRow(csv, "E1", "topk_heap_aleatorio", n, k, repetitions, m, n * lgK, kSeed);
        Report(log, "E1", "topk_heap_aleatorio", n, k, m);

        m = Measure(repetitions, nothing, [&] { sink = sink + TopK(increasing, k).size(); });
        WriteCsvRow(csv, "E1", "topk_heap_pior_caso", n, k, repetitions, m, n * lgK, kSeed);
        Report(log, "E1", "topk_heap_pior_caso", n, k, m);

        m = Measure(repetitions, nothing,
                    [&] { sink = sink + FullRanking(randomFollowers)[0]; });
        WriteCsvRow(csv, "E1", "heapsort_completo", n, k, repetitions, m, n * lgN, kSeed);
        Report(log, "E1", "heapsort_completo", n, k, m);
    }
}

void RunE2(std::ostream& csv, std::ostream& log,
           const std::vector<int>& sizes, int repetitions) {
    const UnionFindMode modes[] = {UnionFindMode::Naive, UnionFindMode::ByRank,
                                   UnionFindMode::ByRankWithCompression};
    auto nothing = [] {};
    for (int n : sizes) {
        std::mt19937 rng(kSeed + n);
        std::vector<int> targets = RandomValues(n, n - 1, rng);      // buscas da corrente
        std::vector<int> pairs = RandomValues(4 * n, n - 1, rng);    // carga aleatória

        for (UnionFindMode mode : modes) {
            std::string name = ModeName(mode);

            // Corrente: u(0,1), u(1,2), ..., depois n buscas aleatórias.
            Measurement m = Measure(repetitions, nothing, [&] {
                UnionFind uf(n, mode);
                for (int i = 0; i + 1 < n; ++i) uf.UnionSet(i, i + 1);
                long long total = 0;
                for (int t : targets) total += uf.FindSet(t);
                sink = sink + total;
            });
            WriteCsvRow(csv, "E2", name + "_corrente", n, 0, repetitions, m,
                        UnionFindCost(mode, n), kSeed + n);
            Report(log, "E2", name + "_corrente", n, 0, m);

            // Aleatória: n uniões e n consultas intercaladas, entre pares aleatórios.
            m = Measure(repetitions, nothing, [&] {
                UnionFind uf(n, mode);
                long long total = 0;
                for (int i = 0; i < n; ++i) {
                    uf.UnionSet(pairs[4 * i], pairs[4 * i + 1]);
                    total += uf.IsSameSet(pairs[4 * i + 2], pairs[4 * i + 3]);
                }
                sink = sink + total;
            });
            WriteCsvRow(csv, "E2", name + "_aleatoria", n, 0, repetitions, m,
                        UnionFindCost(mode, n), kSeed + n);
            Report(log, "E2", name + "_aleatoria", n, 0, m);
        }
    }
}

void RunE4(std::ostream& csv, std::ostream& log,
           const std::vector<int>& sizes, int repetitions) {
    auto nothing = [] {};
    for (int n : sizes) {
        std::mt19937 rng(kSeed + n);
        std::vector<int> seq = RandomPermutation(n, rng);
        double lgN = std::log2(n > 1 ? n : 2);

        Measurement m = Measure(repetitions, nothing,
                                [&] { sink = sink + CountInversions(seq); });
        WriteCsvRow(csv, "E4", "mergesort", n, 0, repetitions, m, n * lgN, kSeed + n);
        Report(log, "E4", "mergesort", n, 0, m);

        m = Measure(repetitions, nothing,
                    [&] { sink = sink + CountInversionsBruteForce(seq); });
        WriteCsvRow(csv, "E4", "forca_bruta", n, 0, repetitions, m,
                    static_cast<double>(n) * n, kSeed + n);
        Report(log, "E4", "forca_bruta", n, 0, m);
    }
}

bool RunBenchmark(const std::string& csvPath, std::ostream& log) {
    std::ofstream csv(csvPath);
    if (!csv) {
        log << "Erro: não foi possível criar " << csvPath << '\n';
        return false;
    }
#ifndef __OPTIMIZE__
    log << "Aviso: programa compilado sem otimização. Para o relatório, compile com -O2.\n";
#endif
    const int repetitions = 5;
    const std::vector<int> sizes = {1000, 2000, 4000, 8000, 16000, 32000};  // dobram
    const std::vector<int> kValues = {16, 128, 1024, 8192, 65536, 524288};  // x8
    // Progressão 2 * 1,45^i arredondada; o piloto limitou a recursão a 13 palavras.
    const std::vector<int> tamanhosLcs = {2, 3, 4, 6, 9, 13};

    WriteCsvHeader(csv);
    log << "E1: Top-K × heapsort (n = 1000000)...\n";
    RunE1(csv, log, 1000000, kValues, repetitions);
    log << "E2: union-find (m = 2n operações)...\n";
    RunE2(csv, log, sizes, repetitions);
    log << "E3: LCS recursiva e com tabela...\n";
    executarE3(csv, log, tamanhosLcs, repetitions, kSeed);
    log << "E4: inversões...\n";
    RunE4(csv, log, sizes, repetitions);
    csv.close();
    if (!csv) {
        log << "Erro: falha ao gravar " << csvPath << '\n';
        return false;
    }
    log << "Resultados gravados em " << csvPath << '\n';
    return true;
}
