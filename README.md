# Valorant Competition Organizer

Sistema em C para organizar campeonatos de Valorant, com cadastro de equipes, montagem de grupos e chaveamentos, registro e simulação de partidas e salvamento do progresso.

## Integrantes
- Germano Carlos Luckner
- Guilherme Neves César da Silva

## Descrição do sistema
O sistema gerencia campeonatos com 2, 4, 8, 16 ou 32 equipes. Permite cadastrar equipes com cinco titulares e até dois reservas, criar chaveamentos manual ou automaticamente, acompanhar partidas da fase de grupos e do mata-mata e consultar resultados e classificação.

Também é possível buscar, editar e remover equipes, alterar resultados de partidas e salvar ou carregar o campeonato em arquivo binário.

## Como compilar e executar
O projeto pode ser compilado com um compilador de C, como o GCC, e editado em uma IDE ou editor como o Visual Studio Code. No Windows, é possível usar o MinGW para disponibilizar o GCC.

Na pasta do projeto, compile todos os arquivos `.c` com:

```bash
gcc -std=c99 main.c menu.c arquivos.c equipes.c jogos.c chaves.c buscador.c -o sistema
```

Execute no Linux ou macOS:

```bash
./sistema
```

No Windows, execute:

```bash
sistema.exe
```

Ao iniciar, escolha criar um novo save ou abrir um existente. O programa solicitará o nome do arquivo; os saves são armazenados com a extensão `.bin`.

> Certifique-se de incluir todos os arquivos `.c` e `.h` do projeto na compilação ou no projeto da IDE.

## Módulos do projeto
| Arquivo | Responsabilidade |
|---------|------------------|
| `main.c` | Ponto de entrada do programa; chama o menu principal. |
| `menu.c` / `menu.h` | Exibe os menus e coordena as operações de equipes, jogos, chaveamento e salvamento. |
| `estruturas.h` | Declara as estruturas de equipe, jogo, chave e campeonato. |
| `equipes.c` / `equipes.h` | Cria, lista, edita, remove, organiza e verifica equipes. |
| `jogos.c` / `jogos.h` | Define e executa partidas, controla as fases do campeonato e permite consultar ou editar jogos e resultados. |
| `chaves.c` / `chaves.h` | Cria chaveamentos manuais ou aleatórios e exibe os grupos e chaves. |
| `buscador.c` / `buscador.h` | Busca uma equipe pelo nome e mostra seus dados. |
| `arquivos.c` / `arquivos.h` | Cria, lê e grava os arquivos binários de salvamento. |

## Principais structs utilizadas
- `struct equipe`: nome da equipe, quantidade e nomes dos integrantes e pontuação.
- `struct jogo`: nomes das equipes participantes e resultado da partida.
- `struct chaves`: armazena as equipes de uma chave ou grupo.
- `struct campeonato`: reúne equipes, jogos, chaveamentos, contadores e fase atual do campeonato.

## Principais funções
- `menu()`: controla o fluxo principal e apresenta as opções do sistema.
- `criarEquipe()`, `editarEquipe()`, `apagarEquipe()` e `mostrarEquipes()`: gerenciam as equipes cadastradas.
- `buscador()`: localiza uma equipe pelo nome.
- `chaveamentoManual()` e `chaveamentoAleatorio()`: montam os grupos ou chaves.
- `simularCampeonato()`, `faseDeGrupos()` e `mataMata()`: conduzem a simulação das partidas e fases.
- `mostrarJogos()`, `buscarJogo()` e `editarJogo()`: consultam partidas e permitem alterar resultados.
- `criar()`, `ler()` e `salvar()`: criam, carregam e salvam o campeonato.

## Arquivos utilizados para armazenamento
O progresso do campeonato é armazenado em arquivos binários com extensão `.bin`. O nome é informado pelo usuário ao criar ou abrir um save.

## Regras de negócio implementadas
- O campeonato aceita 2, 4, 8, 16 ou 32 equipes.
- Cada equipe deve ter no mínimo cinco e no máximo sete integrantes (cinco titulares e até dois reservas).
- Os nomes das equipes cadastradas devem ser únicos.
- Na fase de grupos, cada grupo reúne quatro equipes; o sistema registra os jogos e a pontuação.
- Uma vitória vale 3 pontos, um empate vale 1 ponto para cada equipe e uma derrota vale 0 pontos.
- Empates não são permitidos na fase eliminatória.
- O sistema ordena as equipes de acordo com a pontuação e permite acompanhar a classificação.
- O usuário pode salvar o campeonato e retomá-lo posteriormente a partir do arquivo `.bin`.

## Principais decisões tomadas durante o desenvolvimento
- O projeto foi dividido em módulos `.c` e arquivos de cabeçalho `.h`, separando as responsabilidades do sistema.
- Os dados do campeonato são organizados por meio de `structs` e arrays de tamanho fixo.
- O chaveamento pode ser montado manualmente ou de forma aleatória.
- O progresso é persistido em formato binário para permitir que um campeonato seja retomado.
- O campeonato é organizado em fase de grupos e fase eliminatória, com pontuação usada para ordenar as equipes.

## Registro do uso de ferramentas de IA
As ferramentas de IA foram utilizadas para esclarecer dúvidas, revisar e corrigir códigos previamente formulados e auxiliar na digitação.

- [ChatGPT](https://chatgpt.com/): usado principalmente para tirar dúvidas.
- [Copilot](https://copilot.com/pt-br/), integrado ao Visual Studio Code: usado para auxiliar na correção do código e completar algumas linhas. O Copilot integrado ao Github também foi utilizado, com o intuito de escrever este README.md, logo antes de ser revisado pelo grupo.
- [Gemini](https://gemini.google.com/app?hl=pt-BR): usado para encontrar algumas informações rapidamente.

## Referências
- [Documentação da biblioteca stdio](https://cplusplus.com/reference/cstdio/)
- [Documentação da biblioteca stdlib](https://cplusplus.com/reference/cstdlib/)
- [Include guards](https://en.wikipedia.org/wiki/Include_guard)
