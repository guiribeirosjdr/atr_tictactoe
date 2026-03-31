# atr_tictactoe
# Jogo da Velha Concorrente (Tic-Tac-Toe) - ATR UFMG 2026.1

Este projeto é a resolução de um trabalho prático da disciplina de Automação em Tempo Real. O objetivo foi implementar um jogo da velha onde dois jogadores (threads) jogam simultaneamente, garantindo a integridade dos dados e a alternância de turnos através de diretivas de sincronização em C++.

##  Descrição do Problema
Originalmente, o projeto apresentava condições de corrida (*race conditions*), onde as threads dos jogadores acessavam o tabuleiro ao mesmo tempo ou jogavam fora de sua vez. A solução exigia o uso de exclusão mútua e coordenação entre threads.

##  Tecnologias Utilizadas
* **Linguagem:** C++ ou superior
* **Biblioteca de Threads:** `<thread>`
* **Sincronização:** `<mutex>` e `<condition_variable>`
* **Sistema Operacional:** Linux 

##  Estrutura da Solução
A implementação segue a arquitetura solicitada no roteiro:

- **Classe TicTacToe:** Gerencia o estado do jogo (matriz 3x3), valida vitórias/empates e controla o acesso ao tabuleiro via Mutex.
- **Classe Player:** Define o comportamento dos jogadores com estratégias de jogo "Sequencial" e "Aleatória", rodando em threads independentes.
- **Sincronização:**
    - `std::mutex`: Garante que apenas uma thread altere o tabuleiro por vez.
    - `std::condition_variable`: Suspende a thread do jogador que não está na vez, evitando o consumo desnecessário de CPU (*busy waiting*).
