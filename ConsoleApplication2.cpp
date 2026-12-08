#include <conio.h>
#include <iostream>
#include <cstdlib>


using namespace std;

const int WIDTH = 20;
const int HEIGHT = 12;

char gameMap[HEIGHT][WIDTH+1] = {
    "####################",
    "#                  #",
    "#                  #",
    "#    ##            #",
    "#                  #",
    "#          ##      #",
    "#                  #",
    "#                  #",
    "#      ##          #",
    "#                  #",
    "#                  #",
    "####################"
};
// Нач позиция танка игрока и врагов
int playerX = 1;
int playerY = 1;

int enemyX = 16;
int enemyY = 2;

int enemy2X = 16;
int enemy2Y = 8;

void drawMap() {

    system("cls");

    for (int y = 0; y < HEIGHT; y++) {

        for (int x = 0; x < WIDTH; x++) {

            // Проверяем, нахожд игрока
            if (x == playerX && y == playerY) {
                cout << "P";
            }
            else if (x == enemyX && y == enemyY) {
                cout << "E";
            }
            else if (x == enemy2X && y == enemy2Y) {
                cout << "E";
            }
            else {
                cout << gameMap[y][x];
            }

        }

        cout << endl;
    }
}
void movePlayer() {

    char key = _getch();

    int newX = playerX;
    int newY = playerY;

    //  направление движения

    if (key == 'w' || key == 'W' || key == 'ц' || key == 'Ц') {
        newY--;
    }
    else if (key == 's' || key == 'S' || key == 'ы' || key == 'Ы') {
        newY++;
    }
    else if (key == 'a' || key == 'A' || key == 'ф' || key == 'Ф') {
        newX--;
    }
    else if (key == 'd' || key == 'D' || key == 'в' || key == 'В') {
        newX++;
    }
    else if (key == 'q' || key == 'Q' || key == 'й' || key == 'Й') {
        exit(0);
    }

    

    // Проверяем границы карты
    if (newX >= 0 && newX < WIDTH &&
        newY >= 0 && newY < HEIGHT) {

        // Проверяем стену
        if (gameMap[newY][newX] != '#') {
            playerX = newX;
            playerY = newY;
        }
    }
}


int main() {

    cout << "Welcome to Tank Game!" << endl;

    while (true) {
        drawMap();

        cout << "\nWASD - Move | Q - Exit " << endl;

        movePlayer();
    }

    return 0;
}
