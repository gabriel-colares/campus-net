# Diário de desenvolvimento do CampusNet

Nós, Gabriel Soares Colares e Eduardo Bandeira Oliveira, reunimos neste diário o que fizemos, as dificuldades e como as resolvemos. O diário é retrospectivo: as datas deste repositório reconstituem a sequência aproximada do trabalho. Nas semanas 2 e 3, Gabriel descreve dificuldades identificáveis a partir do código e dos testes.

## 1ª semana: 22 a 28 de novembro de 2026

| Membro | O que fiz | Erro ou dificuldade | Como resolvi |
| --- | --- | --- | --- |
| Gabriel | Montei a base do projeto, preparei os dados de exemplo e as instruções de compilação, publiquei a proposta de modelagem, montei o menu inicial e implementei os leitores do campus. | Tive dificuldade para organizar os arquivos e entender como ligar a mesma biblioteca ao executável e aos testes no CMake. Na leitura dos dados, precisei evitar que uma conversão parcial aceitasse 42x como se fosse 42 ou que um número fora do intervalo de int passasse pela validação. | Usei o [tutorial de CMake do Armen Deroian](https://articles.armenderoian.dev/articles/cmake-tutorial) para entender os alvos e montar a estrutura. Para a leitura, consultei [4 formas de ler arquivos com C++](https://terminalroot.com.br/2023/01/4-formas-de-ler-arquivos-com-cpp.html) e [3 formas de verificar se uma string tem somente números em C++](https://terminalroot.com.br/2022/10/3-formas-de-verificar-se-uma-string-tem-somente-numeros-em-cpp.html). Usei std::from_chars e conferi tanto o código de erro quanto a posição onde a conversão parou. |
| Eduardo | Implementei e testei union-find para o RF4 após a reunião de 21/11. Preparei mergesort, agenda (RF7), inversões (RF8) e o heap do Top-K (RF5). | Na agenda, um teste aleatório mostrou que selecionar primeiro um evento de duração zero podia eliminar outro evento que terminava no mesmo horário, embora os dois coubessem. | Passei a ordenar pelo menor início quando os horários de término empataram. Conferi o resultado comparando a agenda com força bruta. |

**Eduardo:** Parti de um [vídeo da Tamarutaca Unifei](https://www.youtube.com/watch?v=cuezLZvnoms) para implementar union-find. Adaptei os métodos e acrescentei os contadores do RF4. Também movi os testes para a estrutura do projeto e os registrei no CMake. No Windows, corrigi o PATH e usei o gerador MinGW Makefiles depois de uma falha com o NMake. Usei o Claude para tirar dúvidas, revisar o código e montar testes.

## 2ª semana: 29 de novembro a 5 de dezembro de 2026

| Membro | O que fiz | Erro ou dificuldade | Como resolvi |
| --- | --- | --- | --- |
| Gabriel | Liguei o carregamento dos arquivos à opção 1, montei os grafos e implementei a DFS de amizades, a BFS para graus de separação e a DFS para pré-requisitos. | Na consulta de caminhos, precisei separar o ID público do índice interno do vértice. Se eu usasse o ID diretamente como índice, o erro poderia passar despercebido enquanto os IDs fossem consecutivos e apareceria quando houvesse lacunas ou os alunos viessem em outra ordem. | Converti os IDs da origem e do destino para índices antes de chamar a BFS. Mantive os predecessores em índices internos e converti de volta para os IDs dos alunos ao exibir a cadeia. |
| Eduardo | Implementei o relatório mensal de comunidades e liguei as opções 4, 5, 7 e 8 ao menu. Criei os benchmarks E1, E2 e E4 e passei a exibir os nomes dos alunos nas consultas. | No modo ingênuo do union-find, uma sequência de uniões pode formar uma corrente. Se eu reutilizasse a busca recursiva sem compressão, a profundidade da pilha cresceria junto com a corrente. | Troquei a busca sem compressão por um laço que sobe até a raiz e mantive a versão recursiva no modo com compressão. Testei uma corrente de 100 mil alunos com uma pilha de 1 MB. |

## 3ª semana: 6 a 12 de dezembro de 2026

| Membro | O que fiz | Erro ou dificuldade | Como resolvi |
| --- | --- | --- | --- |
| Gabriel | Implementei a comparação de perfis por LCS e o benchmark E3, completei o gerador, corrigi a contagem de seguimentos distintos, reorganizei o código e diversifiquei a base de alunos. | Calcular o comprimento da LCS não bastava para mostrar as palavras em comum. Ao cruzar perfis com termos repetidos ou em ordem diferente, eu poderia obter o comprimento certo e ainda reconstruir palavras na ordem errada. | Usei a tabela de programação dinâmica para voltar pelos prefixos. Quando as palavras coincidiam, andei na diagonal e preenchi a saída de trás para frente. Quando divergiam, andei na direção que preservava o melhor comprimento, com desempate fixo. Conferi tanto o comprimento quanto a sequência reconstruída no teste com palavras repetidas. |
| Eduardo | Preparei os resultados de E1, E2 e E4, unifiquei os leitores, registrei as sementes, implementei a geração de relações, eventos e rankings e preparei o roteiro e os slides. | As opções 4, 5 e 8 rejeitavam IDs que a opção 1 aceitava. Ao unificar a leitura, precisei também garantir que o Top-K continuasse desempatando pelo menor ID cadastrado, mesmo com os alunos em outra ordem no arquivo. | Usei o leitor compartilhado, mantive o desempate pelo ID original no RF5 e testei o menu com IDs invertidos. Também removi do CMake a referência ao leitor antigo. |

**Eduardo:** Também troquei os nomes dos métodos do union-find e atualizei as chamadas nos testes no mesmo commit. Validei a mudança com o ctest.

## 4ª semana: 13 e 14 de dezembro de 2026

| Membro | O que fiz | Erro ou dificuldade | Como resolvi |
| --- | --- | --- | --- |
| Gabriel | Usei o DOCX de teoria e experimentos do Eduardo como base e complementei o [relatório final](docs/relatorio-final.pdf) com a modelagem, a análise de BFS e DFS, a comparação por LCS e a discussão de E3. Consolidei os quatro gráficos e atualizei o README e o diário. | Nenhum erro registrado. | — |
| Eduardo | Escrevi o documento *CampusNet — Teoria e experimentos* (DOCX), com a análise teórica de comunidades, Top-K, agenda e inversões, e a discussão dos experimentos E1, E2 e E4. Também preparei os slides da apresentação. | Nenhum erro registrado. | — |
