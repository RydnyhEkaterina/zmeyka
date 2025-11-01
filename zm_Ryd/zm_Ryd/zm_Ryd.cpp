#include <iostream>
#include <conio.h>
#include <windows.h>
#include <io.h>
#include <fcntl.h>
using namespace std;

struct Position {
    int x, y;
    Position(int x = 0, int y = 0) : x(x), y(y) {}

    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
};

struct SnakeNode {
    Position pos;
    SnakeNode* next;
    SnakeNode(Position p, SnakeNode* n = nullptr) : pos(p), next(n) {}
};

class Snake {
private:
    SnakeNode* head;
    char direction;

public:
    Snake() {
        head = new SnakeNode(Position(10, 10));
    }

    ~Snake() {
        while (head != nullptr) {
            SnakeNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void grow() {
        SnakeNode* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = new SnakeNode(current->pos);
    }

    void move() {
        Position prev = head->pos;

        switch (direction) {
        case 'w': head->pos.y--; break;
        case 's': head->pos.y++; break;
        case 'a': head->pos.x--; break;
        case 'd': head->pos.x++; break;
        }

        SnakeNode* current = head->next;
        while (current != nullptr) {
            Position temp = current->pos;
            current->pos = prev;
            prev = temp;
            current = current->next;
        }
    }

    void changeDirection(char newDir) {
        direction = newDir;
    }

    bool checkSelfCollision() {
        SnakeNode* current = head->next;
        while (current != nullptr) {
            if (head->pos == current->pos) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    bool checkWallCollision(int width, int height) {
        return head->pos.x < 0 || head->pos.x >= width ||
            head->pos.y < 0 || head->pos.y >= height;
    }

    bool positSnake(Position pos) {
        SnakeNode* current = head;
        while (current != nullptr) {
            if (current->pos == pos) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    Position getHeadPosition() {
        return head->pos;
    }
};

class Game {
private:
    static const int width = 40;
    static const int height = 20;

    Snake snake;
    Position food;
    int score;
    bool gameOver;

public:
    Game() : score(0), gameOver(false) {
        spawnFood();
    }

    void spawnFood() {
        do {
            food.x = rand() % width;
            food.y = rand() % height;
        } while (snake.positSnake(food));
    }

    void draw() {
        system("cls");

        for (int i = 0; i < width + 2; i++) cout << "#";
        cout << endl;

        for (int y = 0; y < height; y++) {
            cout << "#";
            for (int x = 0; x < width; x++) {
                Position pos(x, y);

                if (pos == snake.getHeadPosition()) {
                    cout << "O";
                }
                else if (snake.positSnake(pos)) {
                    cout << "o";
                }
                else if (pos == food) {
                    cout << "*";
                }
                else {
                    cout << " ";
                }
            }
            cout << "#" << endl;
        }

        for (int i = 0; i < width + 2; i++) cout << "#";
        cout << endl;
    }

    void processInput() {
        if (_kbhit()) {
            char key = tolower(_getch());
            if (key == 'w' || key == 's' || key == 'a' || key == 'd') {
                snake.changeDirection(key);
            }
        }
    }

    void update() {
        snake.move();

        if (snake.checkWallCollision(width, height) || snake.checkSelfCollision()) {
            gameOver = true;
            return;
        }

        if (snake.getHeadPosition() == food) {
            score += 10;
            snake.grow();
            spawnFood();
        }
    }

    void run() {
        while (!gameOver) {
            draw();
            processInput();
            update();
            Sleep(200);
        }

        system("cls");
        cout << "ИГРА ОКОНЧЕНА! " << "Ваш счет: " << score << endl;
    }
};

int main() {
    setlocale(0, "Russian");

    Game game;
    game.run();
    return 0;
}