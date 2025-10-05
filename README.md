# Jogo da Velha (C)

Implementação do clássico **Jogo da Velha** (tic-tac-toe) para **dois jogadores no terminal**.

> **Tecnologias**: Linguagem C, Lógica de Programação, Estruturas de Dados

## 🎮 Como jogar
- O jogo é para **2 jogadores** (X e O) no mesmo teclado.
- O tabuleiro é numerado de **1 a 9** assim:
```
1 | 2 | 3
--+---+--
4 | 5 | 6
--+---+--
7 | 8 | 9
```
- Na sua vez, digite o número da casa vazia onde deseja jogar.

## ▶️ Como compilar e executar

### Windows (MinGW / gcc)
1. Instale o MinGW-w64 ou o `gcc` do MSYS2.
2. No terminal (PowerShell ou Git Bash), dentro da pasta do projeto:
```bash
gcc -Wall -Wextra -O2 -o tic_tac_toe src/tic_tac_toe.c
./tic_tac_toe
```

### Linux / macOS
```bash
gcc -Wall -Wextra -O2 -o tic_tac_toe src/tic_tac_toe.c
./tic_tac_toe
```

### Usando Makefile (todas as plataformas com `make` disponível)
```bash
make
./tic_tac_toe
# Limpar binário
make clean
```

## 🗂 Estrutura
```
tic-tac-toe-c/
  src/
    tic_tac_toe.c
  Makefile
  README.md
  .gitignore
```

## ✅ Recursos do jogo
- Impressão de tabuleiro em ASCII
- Validação de entrada
- Detecção de vitória/empate
- Alternância automática entre jogadores
- Reiniciar partida sem fechar o programa

## 📝 Licença
MIT
