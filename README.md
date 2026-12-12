# CampusNet

Rede social acadêmica em C++17 para a disciplina de Estrutura de Dados
Avançada do IFAM. O projeto está na fase inicial.

## Como rodar

Requisitos: `g++`, `make` e CMake 3.21 ou superior.

```sh
make build  # Compila o programa
make run    # Executa o programa compilado
make test   # Compila e executa a suíte com CTest
```

O modo padrão é Release. Acrescente `PRESET=debug` ao comando para usar Debug.

## Dados de demonstração

`dados/grade.txt` segue a matriz dos oito períodos do PPC de Ciência da
Computação do IFAM Campus Manaus Centro (2025, seção 12, pp. 39–42).
São 46 componentes e 44 pré-requisitos. As três posições de optativas
(`OPT1`, `OPT2` e `OPT3`) aparecem como na matriz.

Na base de demonstração, cursos, períodos, perfis, rankings e relações
dos alunos são dados de exemplo.

| Opção | Caso para testar |
| --- | --- |
| 1–2 | Consulte o aluno `42`, sem amizades nem seguidores. `c 0 4` encontra uma cadeia de quatro graus; `c 0 42` não encontra caminho. |
| 3 | Consulte `ATP` (sem pré-requisitos), `PAA` (diretos e indiretos) e `TCC` (quatro diretos). A suíte cobre também grade vazia e ciclos. |
| 4 | Compare `20 30` e `0 42`; em setembro restam 29 comunidades, incluindo os alunos sem amizades. |
| 5 | Use `K = 4`: `20` vence o empate com `24`. Após `s 42 24`, `24` entra no Top-4. |
| 6 | `c 20 24` compara perfis idênticos; `c 20 42` compara com um perfil vazio; `c 52 59` encontra quatro palavras em comum. |
| 7 | A agenda seleciona 9 de 14 eventos. Abertura e Credenciamento terminam no mesmo horário. |
| 8 | Compare `0 20` (0 inversões), `0 24` (1), `0 30` (45) e `0 42` (conjuntos de itens diferentes). |
| 9 | O benchmark usa instâncias próprias e grava `benchmark.csv`. |

## Como usar uma base de dados própria

Coloque `alunos.txt`, `relacoes.txt`, `grade.txt`, `eventos.txt` e `rankings.txt`
na mesma pasta, seguindo os formatos do enunciado. A pasta pode ficar fora
do repositório. Informe o caminho pela variável `DADOS`:

```sh
make run DADOS="./caminho-dados-novo"
make run PRESET=debug DADOS="/caminho/para/minha base"
```

`make run` compila se o executável ainda não existir e usa `dados/` quando
`DADOS` não é informado. Para recompilar antes de rodar, use
`make build && make run DADOS="./caminho-dados-novo"`.

## Como adicionar um teste

1. Crie, por exemplo, `testes/teste_novo.cpp` com `main()` e as verificações.
2. No bloco dos testes do `CMakeLists.txt`, registre o executável:

   ```cmake
   add_executable(teste_novo testes/teste_novo.cpp)
   add_test(NAME teste_novo COMMAND teste_novo)
   ```

   Os alvos desse bloco já são ligados a `campusnet_core` e têm `assert` ativo
   em Release.
3. Rode `make test`. Para repetir apenas o novo teste depois de compilar,
   use `ctest --test-dir build/release -R '^teste_novo$' --output-on-failure`.

Se o teste precisa ler arquivos, guarde os cinco arquivos do cenário em
uma pasta própria, como `testes/dados/grade_com_ciclo/`. Passe esse caminho
à ação testada ou a `carregarDados()`. O CTest roda todos os testes a partir
da raiz do projeto, então o caminho relativo funciona sem configuração
extra. Preserve os arquivos de `dados/`, dos quais alguns testes dependem,
e grave arquivos gerados pelo teste no diretório de build.

**Diário da equipe:** em construção.
