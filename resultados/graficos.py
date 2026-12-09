# graficos.py
# Gera os gráficos dos experimentos E1, E2 e E4 a partir de benchmark.csv
# (gravado pela opção 9 do menu). Para cada experimento: tempo medido (com o
# desvio padrão como barra de erro) e a razão tempo / f(n), que deve ficar
# constante se a complexidade prevista estiver certa.
#
# Uso (na pasta do projeto):  python resultados/graficos.py
# Precisa de: Python 3 e matplotlib (pip install matplotlib).
# Autor: Eduardo Bandeira

import csv
import os

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

PASTA = os.path.dirname(os.path.abspath(__file__))
CORES = ["#257de0", "#f47230", "#00b894"]  # sempre nesta ordem
MARCAS = ["o", "s", "^"]                   # forma diferente para cada série
TEXTO = "#191919"
SECUNDARIO = "#666666"

plt.rcParams.update({
    "font.size": 10,
    "axes.edgecolor": SECUNDARIO,
    "axes.labelcolor": TEXTO,
    "xtick.color": SECUNDARIO,
    "ytick.color": SECUNDARIO,
    "axes.spines.top": False,
    "axes.spines.right": False,
    "axes.grid": True,
    "grid.color": "#e6e6e6",
    "grid.linewidth": 0.8,
    "legend.frameon": False,
})


def ler_csv():
    with open(os.path.join(PASTA, "benchmark.csv"), encoding="utf-8") as f:
        return list(csv.DictReader(f))


def serie(linhas, experimento, algoritmo, eixo_x):
    pts = [l for l in linhas if l["experimento"] == experimento and l["algoritmo"] == algoritmo]
    x = [int(l[eixo_x]) for l in pts]
    media = [float(l["media_ms"]) for l in pts]
    desvio = [float(l["desvio_ms"]) for l in pts]
    razao = [float(l["razao_ns"]) for l in pts]
    return x, media, desvio, razao


def rotulo(v):
    # 1000 -> "1k", 1000000 -> "1M"; potências de 2 do E1 ficam como estão.
    if v % 1000000 == 0:
        return f"{v // 1000000}M"
    if v % 1000 == 0:
        return f"{v // 1000}k"
    return f"{v:,}".replace(",", ".")


def marcas_x(ax, x):
    # Marcas do eixo x exatamente nos tamanhos medidos.
    ax.set_xticks(x)
    ax.set_xticklabels([rotulo(v) for v in x])
    ax.minorticks_off()


def painel_tempo(ax, linhas, experimento, series, eixo_x, titulo, rotulo_x,
                 posicao_legenda="upper left"):
    for i, (algoritmo, nome) in enumerate(series):
        x, media, desvio, _ = serie(linhas, experimento, algoritmo, eixo_x)
        ax.errorbar(x, media, yerr=desvio, color=CORES[i], marker=MARCAS[i], markersize=6,
                    linewidth=2, capsize=3, label=nome)
    ax.set_xscale("log", base=2)
    ax.set_yscale("log")
    marcas_x(ax, x)
    ax.set_title(titulo, loc="left", color=TEXTO)
    ax.set_xlabel(rotulo_x)
    ax.set_ylabel("tempo médio (ms, escala log)")
    ax.legend(loc=posicao_legenda)


def painel_razao(ax, linhas, experimento, algoritmo, eixo_x, cor, marca, titulo, rotulo_x):
    x, _, _, razao = serie(linhas, experimento, algoritmo, eixo_x)
    ax.plot(x, razao, color=cor, marker=marca, markersize=6, linewidth=2)
    ax.set_xscale("log", base=2)
    marcas_x(ax, x)
    ax.tick_params(axis="x", labelsize=8)
    ax.set_ylim(0, max(razao) * 1.25)  # começa em zero: não exagera a variação
    ax.set_title(titulo, loc="left", color=TEXTO, fontsize=9)
    ax.set_xlabel(rotulo_x)
    ax.set_ylabel("ns / f(n)")


def grafico_e1(linhas):
    series = [("topk_heap_aleatorio", "Top-K (heap), seguidores aleatórios"),
              ("topk_heap_pior_caso", "Top-K (heap), pior caso"),
              ("heapsort_completo", "Heapsort completo")]
    fns = ["f = n lg K", "f = n lg K", "f = n lg n"]
    fig = plt.figure(figsize=(11, 8))
    grade = fig.add_gridspec(2, 3, height_ratios=[1.3, 1], hspace=0.45, wspace=0.3)
    painel_tempo(fig.add_subplot(grade[0, :]), linhas, "E1", series, "k",
                 "E1 — Top-K com min-heap × heapsort completo (n = 1.000.000)", "K",
                 posicao_legenda="lower right")
    for i, (algoritmo, nome) in enumerate(series):
        painel_razao(fig.add_subplot(grade[1, i]), linhas, "E1", algoritmo, "k", CORES[i],
                     MARCAS[i], f"{nome}\nrazão tempo / ({fns[i]})", "K")
    fig.savefig(os.path.join(PASTA, "E1_topk_heapsort.png"), dpi=150, bbox_inches="tight")
    plt.close(fig)


def grafico_e2(linhas):
    modos = [("ingenuo", "Ingênuo"), ("rank", "Só rank"), ("rank_compressao", "Rank + compressão")]
    fns = ["f = n²", "f = m lg n", "f = m"]
    cargas = [("corrente", "corrente", "carga corrente (pior caso do ingênuo)"),
              ("aleatoria", "aleatória", "carga aleatória")]
    fig = plt.figure(figsize=(12, 11))
    grade = fig.add_gridspec(3, 3, height_ratios=[1.3, 1, 1], hspace=0.6, wspace=0.3)
    topo = grade[0, :].subgridspec(1, 2, wspace=0.25)
    for c, (carga, curto, nome_carga) in enumerate(cargas):
        series = [(f"{m}_{carga}", nome) for m, nome in modos]
        painel_tempo(fig.add_subplot(topo[0, c]), linhas, "E2", series, "n",
                     f"E2 — union-find, {nome_carga}", "n (m = 2n operações)")
        for i, (algoritmo, nome) in enumerate(series):
            painel_razao(fig.add_subplot(grade[1 + c, i]), linhas, "E2", algoritmo, "n",
                         CORES[i], MARCAS[i], f"{nome}, {curto}\nrazão tempo / ({fns[i]})", "n")
    fig.savefig(os.path.join(PASTA, "E2_union_find.png"), dpi=150, bbox_inches="tight")
    plt.close(fig)


def grafico_e4(linhas):
    series = [("mergesort", "Mergesort"), ("forca_bruta", "Força bruta")]
    fns = ["f = n lg n", "f = n²"]
    fig = plt.figure(figsize=(10, 8))
    grade = fig.add_gridspec(2, 2, height_ratios=[1.3, 1], hspace=0.45, wspace=0.3)
    painel_tempo(fig.add_subplot(grade[0, :]), linhas, "E4", series, "n",
                 "E4 — contagem de inversões: mergesort × força bruta", "n")
    for i, (algoritmo, nome) in enumerate(series):
        painel_razao(fig.add_subplot(grade[1, i]), linhas, "E4", algoritmo, "n", CORES[i],
                     MARCAS[i], f"{nome}\nrazão tempo / ({fns[i]})", "n")
    fig.savefig(os.path.join(PASTA, "E4_inversoes.png"), dpi=150, bbox_inches="tight")
    plt.close(fig)


if __name__ == "__main__":
    dados = ler_csv()
    grafico_e1(dados)
    grafico_e2(dados)
    grafico_e4(dados)
    print("Gráficos gravados em", PASTA)
