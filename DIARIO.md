# Diário de desenvolvimento do CampusNet

Nós, Gabriel Soares Colares e Eduardo Bandeira Oliveira, reunimos neste diário o que fizemos, as dificuldades e como as resolvemos. O diário é retrospectivo: as datas deste repositório reconstituem a sequência aproximada do trabalho. Nas semanas 2 e 3, Gabriel descreve dificuldades identificáveis a partir do código e dos testes.

## 1ª semana: 22 a 28 de novembro de 2026

| Membro | O que fiz | Erro ou dificuldade | Como resolvi |
| --- | --- | --- | --- |
| Gabriel | Montei a base do projeto, preparei os dados de exemplo e as instruções de compilação, publiquei a proposta de modelagem, montei o menu inicial e implementei os leitores do campus. | Tive dificuldade para organizar os arquivos e entender como ligar a mesma biblioteca ao executável e aos testes no CMake. Na leitura dos dados, precisei evitar que uma conversão parcial aceitasse 42x como se fosse 42 ou que um número fora do intervalo de int passasse pela validação. | Usei o [tutorial de CMake do Armen Deroian](https://articles.armenderoian.dev/articles/cmake-tutorial) para entender os alvos e montar a estrutura. Para a leitura, consultei [4 formas de ler arquivos com C++](https://terminalroot.com.br/2023/01/4-formas-de-ler-arquivos-com-cpp.html) e [3 formas de verificar se uma string tem somente números em C++](https://terminalroot.com.br/2022/10/3-formas-de-verificar-se-uma-string-tem-somente-numeros-em-cpp.html). Usei std::from_chars e conferi tanto o código de erro quanto a posição onde a conversão parou. |
