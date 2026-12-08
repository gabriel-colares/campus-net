#include "benchmark.hpp"

#include <random>

#include "lcs.hpp"

// Com vocabulários disjuntos, cada caso não vazio abre dois ramos.
// Para dois perfis de tamanho n, as folhas são C(2n,n) e o total é 2*C(2n,n)-1.
static double chamadasRecursivas(int tamanho)
{
  double folhas = 1;
  for (int i = 1; i <= tamanho; ++i)
  {
    folhas *= (tamanho + static_cast<double>(i)) / i;
  }
  return 2 * folhas - 1;
}

void executarE3(std::ostream &csv, std::ostream &saida, const std::vector<int> &tamanhos, int repeticoes, unsigned sementeBase)
{
  volatile std::size_t resultadoMedido = 0;
  for (int tamanho : tamanhos)
  {
    const unsigned semente = sementeBase + tamanho;
    std::mt19937 gerador(semente);
    std::uniform_int_distribution<int> palavra(10, 99);
    std::vector<std::string> a(tamanho), b(tamanho);
    // Os prefixos distintos garantem o pior caso da recursão. A geração
    // fica fora do cronômetro e as duas versões recebem os mesmos perfis.
    for (int i = 0; i < tamanho; ++i)
    {
      a[i] = "a" + std::to_string(palavra(gerador));
      b[i] = "b" + std::to_string(palavra(gerador));
    }

    const auto recursiva = Measure(repeticoes, [] {},
      [&]
      {
        resultadoMedido = comprimentoLcsRecursiva(a, b);
      });
    const auto tabela = Measure(repeticoes, [] {},
      [&]
      {
        resultadoMedido = comprimentoLcsPd(a, b);
      });

    WriteCsvRow(csv, "E3", "lcs_recursiva", tamanho, 0, repeticoes, recursiva,
                chamadasRecursivas(tamanho), semente);
    WriteCsvRow(csv, "E3", "lcs_pd", tamanho, 0, repeticoes, tabela,
                static_cast<double>(tamanho) * tamanho, semente);
    saida << "E3  n=" << tamanho << " palavras por perfil"
          << "  recursiva=" << recursiva.meanMs << " ms"
          << "  tabela=" << tabela.meanMs << " ms\n";
  }
  static_cast<void>(resultadoMedido);
}
