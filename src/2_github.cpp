#include <iostream>
#include <random>
#include <thread>
#include <array>
#include <mutex>
#include <condition_variable>
#include <chrono>

class TicTacToe {
private:
    std::array<std::array<char, 3>, 3> board;
    char current_player;
    bool game_over;
    char winner;

    // Mutex para garantir que apenas uma thread acesse os dados por vez
    std::mutex mtx;
    // Variável de condição para gerenciar a alternância de turnos
    std::condition_variable cv;

public:
    TicTacToe() {
        for (auto &row : board) row.fill(' ');
        winner = '-';
        game_over = false;
        
        // Sorteio do jogador inicial (X ou O)
        static std::mt19937 gen(static_cast<unsigned int>(time(0)));
        static std::uniform_int_distribution<int> dist(0, 1);
        current_player = (dist(gen) == 0) ? 'X' : 'O';
    }

    void display_board() {
        std::cout << "\n\n"; 
        for (int i = 0; i < 3; i++) {
            std::cout << " " << board[i][0] << " | " << board[i][1] << " | " << board[i][2] << std::endl;
            if (i != 2) std::cout << "-----------" << std::endl;
        }
        std::cout << std::endl;
    }

    // Função principal de jogada: utiliza o Mutex e a Condition Variable
    bool play_turn(char player, int row, int col) {
        std::unique_lock<std::mutex> lock(mtx);

        // A thread dorme aqui até ser o seu turno ou o jogo acabar
        cv.wait(lock, [this, player] { return current_player == player || game_over; });

        if (game_over) return true;

        // Se a posição escolhida estiver vazia, realiza a jogada
        if (board[row][col] == ' ') {
            board[row][col] = player;
            std::cout << "Jogador " << player << " jogou em (" << row << "," << col << ")" << std::endl;
            display_board();

            // Verifica se a jogada resultou em vitória ou empate
            if (check_win(player)) {
                winner = player;
                game_over = true;
            } else if (check_draw()) {
                winner = 'D';
                game_over = true;
            } else {
                // Passa o turno para o próximo jogador
                current_player = (player == 'X') ? 'O' : 'X';
            }

            // Notifica todas as threads que o estado do jogo mudou
            cv.notify_all();
            // Pequeno delay para tornar a visualização humana possível
            std::this_thread::sleep_for(std::chrono::milliseconds(600));
            return true;
        }

        // Retorna falso se a posição já estiver ocupada (para o player tentar outra)
        return false;
    }

    // Lógica para verificar 3 símbolos iguais em linhas, colunas ou diagonais
    bool check_win(char p) {
        for (int i = 0; i < 3; i++) {
            if ((board[i][0] == p && board[i][1] == p && board[i][2] == p) ||
                (board[0][i] == p && board[1][i] == p && board[2][i] == p)) return true;
        }
        return (board[0][0] == p && board[1][1] == p && board[2][2] == p) ||
               (board[0][2] == p && board[1][1] == p && board[2][0] == p);
    }

    // Verifica se não existem mais espaços vazios no tabuleiro
    bool check_draw() {
        for (auto &row : board) {
            for (char cell : row) if (cell == ' ') return false;
        }
        return true;
    }

    // Acesso thread-safe para checar se o jogo acabou
    bool is_finished() {
        std::lock_guard<std::mutex> lock(mtx);
        return game_over;
    }

    // Acesso thread-safe para obter o vencedor final
    char get_winner() {
        std::lock_guard<std::mutex> lock(mtx);
        return winner;
    }
};

class Player {
private:
    TicTacToe& game;
    char symbol;
    std::string strategy;

public:
    Player(TicTacToe& g, char s, std::string strat) : game(g), symbol(s), strategy(strat) {}

    // Loop de execução da thread do jogador
    void play() {
        while (!game.is_finished()) {
            if (strategy == "sequential") play_sequential();
            else play_random();
        }
    }

    // Estratégia Sequencial: tenta as casas de (0,0) até (2,2) em ordem
    void play_sequential() {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (game.is_finished()) return;
                game.play_turn(symbol, i, j);
            }
        }
    }

    // Estratégia Aleatória: sorteia coordenadas até conseguir uma jogada válida
    void play_random() {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        static std::uniform_int_distribution<> dist(0, 2);

        while (!game.is_finished()) {
            int r = dist(gen);
            int c = dist(gen);
            // play_turn retornará true se a casa estiver livre e for o turno do player
            if (game.play_turn(symbol, r, c)) {
                // Jogada realizada com sucesso
            }
        }
    }
};

int main() {
    TicTacToe game;
    std::cout << "Iniciando Jogo da Velha Concorrente (UFMG 2026.1)..." << std::endl;
    game.display_board();

    // Criação dos objetos jogadores com estratégias diferentes
    Player p1(game, 'X', "sequential");
    Player p2(game, 'O', "random");

    // Lançamento das threads
    std::thread t1(&Player::play, &p1);
    std::thread t2(&Player::play, &p2);

    // Join garante que o main espere as threads terminarem antes de mostrar o resultado
    t1.join();
    t2.join();

    // Resultado final
    char res = game.get_winner();
    if (res == 'D') std::cout << "Resultado: Empate!" << std::endl;
    else std::cout << "Resultado: Vencedor " << res << "!" << std::endl;

    return 0;
}
