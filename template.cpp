#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

enum Difficulty { EASY, HARD };

// ==================== Board : Person 1 ====================
class Board {
private:
    std::vector<std::vector<char> > grid;
    const int size;

public:
    Board(int size = 3) : size(size) {
        // Person 1
    }
    void display() const {
        // Person 1
    }
    bool isValidMove(int row, int col) const {
        // Person 1
        return false;
    }
    bool makeMove(int row, int col, char symbol) {
        // Person 1
        return false;
    }
    bool checkWin(char symbol) const {
        // Person 1
        return false;
    }
    bool isFull() const {
        // Person 1
        return false;
    }
    char getCell(int row, int col) const {
        // Person 1
        return ' ';
    }
    void reset() {
        // Person 1
    }
    int getSize() const {
        // Person 1
        return 0;
    }
};

// ==================== Player : Person 2 ====================
class Player {
private:
    std::string name;
    char symbol;

public:
    Player(const std::string& name, char symbol) {
        // Person 2
    }
    virtual ~Player() {
        // Person 2
    }
    std::string getName() const {
        // Person 2
        return "";
    }
    char getSymbol() const {
        // Person 2
        return ' ';
    }
    void setName(const std::string& name) {
        // Person 2
    }
    virtual void getMove(int& row, int& col) = 0;
};

// ==================== HumanPlayer : Person 2 ====================
class HumanPlayer : public Player {
public:
    HumanPlayer(const std::string& name, char symbol) : Player(name, symbol) {
        // Person 2
    }
    void getMove(int& row, int& col) override {
        // Person 2
    }
};

// ==================== AIPlayer : Person 3 ====================
class AIPlayer : public Player {
private:
    Difficulty difficulty;

    int minimax(const Board& board, bool isMaximizing) const {
        // human mark
        char hSymbol = ' ';
        if(this->getSymbol() == 'O'){
            hSymbol = 'X';
        }else{
            hSymbol = 'O';
        }
        // terminal states
        int score = evaluateBoard(board);
        if(score!=0){
            return score;
        }
        if(board.isFull()){
            return score;
        }
        // recursion
        if(isMaximizing){   // the computer
            int big = -1000;
            for(int i = 0; i<board.getSize(); i++){
                for(int j = 0; j<board.getSize(); j++){
                    if(board.getCell(i,j)==' '){
                        Board copy = board;
                        copy.makeMove(i,j,this->getSymbol());
                        big = max(big,minimax(copy,false));
                    }
                }
            }
            return big;
        }else{              // the player
            int small = 1000;
            for(int i = 0; i<board.getSize(); i++){
                for(int j = 0; j<board.getSize(); j++){
                    if(board.getCell(i,j)==' '){
                        Board copy = board;
                        copy.makeMove(i,j,hSymbol);
                        small = min(small,minimax(copy,true));
                    }
                }
            }
            return small;
        }
    }

public:
    AIPlayer(const std::string& name, char symbol, Difficulty difficulty)
        : Player(name, symbol) {
        this->difficulty = difficulty;
    }
    void getMove(int& row, int& col) override {
        // can't use it due to the board constraint.
    }
    void setDifficulty(Difficulty newDifficulty) {
        this->difficulty = newDifficulty;
    }
    void getRandomMove(const Board& board, int& row, int& col) const {
        vector<vector<int>> possibilities;
        for(int i = 0; i<board.getSize(); i++){
            for(int j = 0; j<board.getSize(); j++){
                if(board.getCell(i,j) == ' '){
                    possibilities.push_back({i,j});
                }
            }
        }
        if(possibilities.empty()){
            row = -1;
            col = -1;
            return;
        }
        int index = rand() % possibilities.size();
        row = possibilities[index][0];
        col =possibilities[index][1];
    }
    void getBestMove(Board& board, int& row, int& col) const {
        int bestScore = -1000;
        row = col = -1;
        for(int i = 0; i<board.getSize(); i++){
            for(int j = 0; j<board.getSize(); j++){
                if(board.getCell(i,j)==' '){
                    Board copy = board;
                    copy.makeMove(i,j,this->getSymbol());
                    int score = minimax(copy,false);
                    if(score > bestScore){
                        bestScore = score;
                        row = i;
                        col = j;
                    }
                }
            }
        }

    }
    int evaluateBoard(const Board& board) const {
        if(board.checkWin(this->getSymbol())){
            return 10;
        }

        char hSymbol = ' ';
        if(this->getSymbol() == 'O'){
            hSymbol = 'X';
        }else{
            hSymbol = 'O';
        }

        if(board.checkWin(hSymbol)){
            return -10;
        }
        return 0;
    }
    Difficulty getDifficulty() const{
        return difficulty;
    }
};
// ==================== Game : Persons 1, 2, 3, 4 ====================
class Game {
private:
    Board board;
    Player* player1;
    Player* player2;
    Player* currentPlayer;
    Player* winner;
    bool exitRequested;

    void playRound()
    {
        board.reset();
        winner = nullptr;
        currentPlayer = player1;

        while (!exitRequested && !checkGameEnd())
        {
            board.display();

            AIPlayer* aiPlayer =
                dynamic_cast<AIPlayer*>(currentPlayer);

            if (aiPlayer != nullptr)
            {
                handleAIMove(aiPlayer);
            }
            else
            {
                handleHumanMove(currentPlayer);
            }

            if (!checkGameEnd() && !exitRequested)
            {
                switchPlayer();
            }
        }

        board.display();
        displayResult();
    }

public:
    Game()
        : board(3),
        player1(nullptr),
        player2(nullptr),
        currentPlayer(nullptr),
        winner(nullptr),
        exitRequested(false)
    {
    }

    ~Game()
    {
        delete player1;
        delete player2;

        player1 = nullptr;
        player2 = nullptr;
        currentPlayer = nullptr;
        winner = nullptr;
    }
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void start()
    {
        cout << "===== TIC TAC TOE =====\n";

        while (!exitRequested)
        {
            showMenu();

            if (exitRequested)
                break;

            if (player1 == nullptr || player2 == nullptr)
                continue;

            playRound();

            if (!exitRequested)
            {
                char choice;

                cout << "\nPlay Again? (y/n): ";
                cin >> choice;

                if (choice != 'y' && choice != 'Y')
                {
                    exitRequested = true;
                }
                else
                {
                    reset();
                }
            }
        }

        cout << "Thanks for playing!\n";
    }
    void showMenu() {
        // Person 2
    }
    void setupPvP() {
        // Person 2
    }
    void setupPvC(Difficulty difficulty) {
        // Person 2
    }
    void switchPlayer() {
        // Person 1
    }
    void handleHumanMove(Player* player) {
        // Person 2
    }
    void handleAIMove(AIPlayer* aiPlayer) {
        int row = -1, col = -1;
        if(aiPlayer->getDifficulty()==EASY){
            aiPlayer->getRandomMove(board,row,col);
        }else{
            aiPlayer->getBestMove(board,row,col);
        }
        if(board.makeMove(row,col,aiPlayer->getSymbol())){;
            cout << "Computer (" << aiPlayer->getSymbol() << ") plays row " << row+1 << ", and column " << col+1 << endl;
        }
    }
    bool checkGameEnd() {
        // Person 1
        return false;
    }
    void displayResult() const {
        // Person 1
    }
    void reset() {
        // Person 1
    }
};

// ==================== main + Tests : Person 4 ====================
#ifdef RUN_TESTS
int main() {
    // Person 4: 14 tests
    return 0;
}
#else
int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    Game game;
    game.start();

    return 0;
}
#endif

