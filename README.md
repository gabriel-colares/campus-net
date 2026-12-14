<p align="center">
  <img src="docs/demo.gif" width="880" alt="CampusNet no terminal: a busca de 0 a 4 mostra quatro graus de separação e a cadeia 0 → 1 → 2 → 3 → 4.">
</p>

<h1 align="center">CampusNet — Rede Social Acadêmica</h1>

<p align="center">
  Trabalho final de Estrutura de Dados Avançada · Ciência da Computação, IFAM Campus Manaus Centro
</p>

<p align="center">
  <a href="#como-executar">🛠️ Como executar</a> ·
  <a href="#testes-personalizados">🧪 Testes</a> ·
  <a href="#benchmark">📊 Benchmark</a> ·
  <a href="DIARIO.md">📓 Diário de desenvolvimento</a> ·
  <a href="#contribuidores">👥 Contribuidores</a>
</p>

## 🎓 Sobre o projeto

O CampusNet é um programa de terminal em C++17 para analisar uma rede social acadêmica. O menu reúne consultas de amizades, seguidores e comunidades, verificação de pré-requisitos, comparação de perfis e rankings e seleção de eventos sem conflito.

[Enunciado do Projeto B (PDF)](docs/enunciado-projeto-b.pdf) · [Proposta de modelagem (PDF)](docs/proposta-de-modelagem.pdf) · [Relatório final (PDF)](docs/relatorio-final.pdf)

## Como executar

Requisitos: `g++` com suporte a C++17, GNU Make e CMake 3.21 ou superior.

```sh
make build  # Compila campus-net e gerador
make run    # Abre o menu com os dados de exemplo
make test   # Compila e roda a suíte com CTest
```

O preset padrão é `release` (`-O2`), com o executável em `build/release/campus-net`. Use `PRESET=debug` para depurar.

## 📂 Dados

O programa usa `dados/` por padrão. Os alunos e as relações são fictícios; a grade de exemplo segue a matriz de Ciência da Computação do IFAM Campus Manaus Centro (PPC de 2025).

Para usar outra base, coloque `alunos.txt`, `relacoes.txt`, `grade.txt`, `eventos.txt` e `rankings.txt` na mesma pasta, conforme a seção 4 do enunciado.

```sh
make run DADOS="/caminho/para/base"
```

## Testes personalizados

1. Crie `testes/teste_novo.cpp` com um `main()` e as verificações com `assert`. Use [`teste_bfs.cpp`](testes/teste_bfs.cpp) como exemplo.
2. Registre o teste em [`CMakeLists.txt`](CMakeLists.txt), junto aos demais testes e antes do bloco que define o diretório de execução:

   ```cmake
   add_executable(teste_novo testes/teste_novo.cpp)
   add_test(NAME teste_novo COMMAND teste_novo)
   ```

3. Rode `make test`. Depois de compilar, para repetir só esse teste, use `ctest --test-dir build/release -R '^teste_novo$' --output-on-failure`.

O CTest executa os testes a partir da raiz do projeto. Se o cenário exigir arquivos de entrada próprios, coloque-os em `testes/dados/<cenario>/` e passe esse caminho ao leitor ou à ação testada.

## Benchmark

```sh
make benchmark
```

O alvo compila em Release e executa E1–E4 (Top-K, union-find, LCS e inversões) com instâncias próprias. O CSV sai em `build/release/benchmark.csv`, com média, desvio padrão e razão tempo/função de custo. A opção **9** do menu também roda os experimentos e, via `make run`, grava `benchmark.csv` na raiz.

O diretório [`resultados/`](resultados/) reúne o CSV e os quatro gráficos da equipe.

## 🗂️ Estrutura

```text
campus-net/
├── src/          # Menu e implementação dos módulos
├── include/      # Cabeçalhos e estruturas
├── dados/        # Base de exemplo
├── testes/       # Testes automatizados
├── docs/         # Enunciado, proposta, relatório final e GIF
├── resultados/   # CSV e gráficos do benchmark
└── DIARIO.md     # Diário de desenvolvimento
```

## Contribuidores

<table>
  <tr>
    <td align="center">
      <a href="https://github.com/gabriel-colares">
        <img src="https://github.com/gabriel-colares.png?size=144" width="72" height="72" alt="Avatar de Gabriel Soares Colares"><br>
      </a>
    </td>
    <td align="center">
      <a href="https://github.com/devBandas">
        <img src="https://github.com/devBandas.png?size=144" width="72" height="72" alt="Avatar de Eduardo Bandeira Oliveira"><br>
      </a>
    </td>
  </tr>
</table>
