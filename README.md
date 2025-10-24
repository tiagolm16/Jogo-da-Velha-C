# Jogo da Velha no Terminal

Esse projeto é meu treino de programação em C bem no começo da faculdade. Resolvi montar o famoso jogo da velha para praticar funções, loops e entrada de dados. A ideia é jogar contra outra pessoa no mesmo computador usando apenas o terminal.

## Como funciona
- O tabuleiro tem 9 casas e começa numerado de 1 a 9.
- Na sua vez, cada jogador escolhe o número da casa desejada.
- O programa troca o número pelo símbolo do jogador (X ou O) e mostra o tabuleiro atualizado.
- O jogo termina quando alguém faz uma linha com três símbolos ou quando o tabuleiro fica cheio.
- No fim de cada partida aparece um placar simples com vitórias e empates acumulados.

## Rodando o jogo
1. Tenha o `gcc` instalado (vem em vários kits de desenvolvimento como MinGW, MSYS2 ou build-essential no Linux).
2. No terminal, entre na pasta do projeto e compile:
   ```bash
   gcc -o tic_tac_toe src/tic_tac_toe.c
   ```
3. Execute o jogo:
   ```bash
   ./tic_tac_toe
   ```
4. Para recompilar depois de mudanças, é só repetir o passo 2.

Se preferir, também deixei um `Makefile`. Assim basta rodar `make` para compilar e `make clean` para apagar o executável.

## Estrutura do projeto
```
Jogo-da-Velha-C/
├── Makefile
├── README.md
└── src/
    └── tic_tac_toe.c
```

## O que ainda posso melhorar
- Aceitar nomes com espaços ou apelidos mais longos.
- Guardar o placar em arquivo para acompanhar várias sessões.
- Criar um modo contra o computador com jogadas simples.
- Tratar melhor quem aperta `Ctrl + D`/`Ctrl + Z` no meio do jogo.

Por enquanto é isso. Se encontrar algum bug ou tiver sugestão, pode mandar! :)
