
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
// Нач позиция танка игрока
int playerX = 1;
int playerY = 1;
void drawMap() {

    system("cls");

    for (int y = 0; y < HEIGHT; y++) {

        for (int x = 0; x < WIDTH; x++) {

            // Проверяем, нахожд игрока
            if (x == playerX && y == playerY) {
                cout << "P";
            }
            else {
                cout << gameMap[y][x];
            }
        }

        cout << endl;
    }
}


int main()
{


        cout << "Welcome to Tank Game!" << endl;

        drawMap();

        return 0;
    }
