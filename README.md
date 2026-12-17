# Jogo da Forca em C++

Projeto desenvolvido em C++ para a disciplina de **Projeto Integrador** do curso de **Análise e Desenvolvimento de Sistemas (ADS)** — 2º Semestre (IFSP).

O programa implementa um **Jogo da Forca** executado via terminal, com modos Single Player e Multiplayer, níveis de dificuldade com banco de palavras em arquivos `.txt`, cadastro de novas palavras e sistema de ranking persistente.

---

## Funcionalidades

- **Modo Single Player**: partidas individuais com escolha de dificuldade:
  - **Fácil** (`facil.txt`): 2 pontos por vitória
  - **Médio** (`medio.txt`): 5 pontos por vitória
  - **Difícil** (`dificil.txt`): 10 pontos por vitória
- **Modo Multiplayer**: disputa entre 2 jogadores ao longo de **4 rodadas** alternadas, acumulando 1 ponto por rodada vencida e registrando o placar final no ranking.
- **Adicionar Palavra**: permite cadastrar novas palavras diretamente pelo menu do jogo em qualquer um dos três níveis (`facil.txt`, `medio.txt` ou `dificil.txt`).
- **Ranking Geral (Top 10)**: salva e soma a pontuação dos jogadores no arquivo `ranking.txt`, exibindo os 10 primeiros colocados ordenados da maior para a menor pontuação.
- **Desenho da Forca em ASCII**: atualização visual a cada erro cometido (5 tentativas por rodada).
- **Validação de Entrada**: impede letras repetidas e entradas inválidas (mais de um caractere ou não alfabéticas).
- **Busca Recursiva de Letras**: verificação da letra digitada na palavra secreta implementada de forma recursiva (`verificarLetraRecursivo`).

> **Observação:** O programa foi desenvolvido para Windows (utiliza `system("CLS")` e `system("pause")`) e não aceita acentuação ou caracteres especiais nas palavras e palpites.

---

## Estrutura dos Arquivos Principais

```text
├── Testefinal.cpp    # Código-fonte final do Jogo da Forca
├── facil.txt         # Banco de palavras do nível Fácil
├── medio.txt         # Banco de palavras do nível Médio
├── dificil.txt       # Banco de palavras do nível Difícil
├── ranking.txt       # Registro persistente de pontuações dos jogadores
├── .gitignore        # Arquivos ignorados pelo Git (executáveis, configs de IDE, etc.)
└── README.md         # Documentação do projeto
```

*(A pasta também mantém arquivos de versões anteriores desenvolvidas durante a evolução do projeto.)*

---

## Como Compilar e Executar

### Pré-requisitos
- Sistema operacional **Windows**
- Compilador C++ (como **MinGW / g++**, **Dev-C++** ou **Code::Blocks**)

### Compilando pelo terminal (`g++`)

1. Abra o terminal na pasta do projeto.
2. Compile o arquivo principal:
   ```bash
   g++ Testefinal.cpp -o JogoDaForca.exe
   ```
3. Execute o jogo:
   ```bash
   .\JogoDaForca.exe
   ```

> **Importante:** Os arquivos `facil.txt`, `medio.txt`, `dificil.txt` e `ranking.txt` precisam estar no mesmo diretório do executável para que o sorteio de palavras e o ranking funcionem corretamente.

---

## Tecnologias Utilizadas

- **C++** (Bibliotecas padrão: `iostream`, `fstream`, `string`, `vector`, `cctype`, `cstdlib`, `ctime`, `algorithm`)
- Persistência de dados em arquivos de texto (`.txt`)
