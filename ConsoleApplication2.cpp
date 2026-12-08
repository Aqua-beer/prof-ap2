#include <conio.h>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>


using namespace std;

int score = 0;

int currentLevel = 1;

const int WIDTH = 20;
const int HEIGHT = 12;
bool bulletActive = false;

int bulletX = 0;
int bulletY = 0;

char bulletDirection = 'd';

char gameMap[HEIGHT][WIDTH+1] = {
    "####################",
    "#                  #",
    "#                  #",
    "#    ##      ##    #",
    "#                  #",
    "#          ##      #",
    "#                  #",
    "#                  #",
    "#      ##          #",
    "#            ##    #",
    "#                  #",
    "####################"
};
// Нач позиция танка игрока 
int playerX = 1;
int playerY = 1;

char playerDirection = 'd';
//состояние враж танков и координаты
bool enemy1Alive = true;
bool enemy2Alive = true;

int enemyX = 16;
int enemyY = 2;

int enemy2X = 16;
int enemy2Y = 8;
void showLevel()
{
    cout << "LEVEL: " << currentLevel << endl;
}
void drawMap() {

    system("cls");

    for (int y = 0; y < HEIGHT; y++) {

        for (int x = 0; x < WIDTH; x++) {

            if (x == playerX && y == playerY) {
                cout << "P";
            }
            else if (enemy1Alive && x == enemyX && y == enemyY) {
                cout << "E";

            }
            else if (enemy2Alive && x == enemy2X && y == enemy2Y) {
                cout << "E";
            }
            else {
                cout << gameMap[y][x];
            }

        }

        cout << endl;
    }   cout << "\nScore: " << score << endl;
    showLevel();

}
void shoot() {

    int shotX = playerX;
    int shotY = playerY;

    
    while (true) {

        if (playerDirection == 'w') shotY--;
        if (playerDirection == 's') shotY++;
        if (playerDirection == 'a') shotX--;
        if (playerDirection == 'd') shotX++;

        
        if (gameMap[shotY][shotX] == '#') {
            break;
        }

        
        if (enemy1Alive &&
            shotX == enemyX && shotY == enemyY) {

            enemy1Alive = false;
            score += 100;
            cout << "\nEnemy 1 destroyed!" << endl;
            break;
        }

        
        if (enemy2Alive &&
            shotX == enemy2X && shotY == enemy2Y) {

            enemy2Alive = false;
            score += 100;
            cout << "\nEnemy 2 destroyed!" << endl;
            break;
        }
    }
}
void movePlayer() {

    if (!_kbhit()) {
        return;
    }

    char key = _getch();

    int newX = playerX;
    int newY = playerY;

    if (key == 'w' || key == 'W' || key == 'ц' || key == 'Ц' ) {
        newY--;
        playerDirection = 'w';
    }
    else if (key == 's' || key == 'S' || key == 'ы' || key == 'Ы') {
        newY++;
        playerDirection = 's';
    }
    else if (key == 'a' || key == 'A' || key == 'ф' || key == 'Ф') {
        newX--;
        playerDirection = 'a';
    }
    else if (key == 'd' || key == 'D' || key == 'в' || key == 'В') {
        newX++;
        playerDirection = 'd';
    }
    else if (key == 'f' || key == 'F' || key == 'а' || key == 'А') {
        shoot();
    }
    else if (key == 'q' || key == 'Q' || key == 'й' || key == 'Й') {
        exit(0);
    }

    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT &&
        gameMap[newY][newX] != '#') {

        playerX = newX;
        playerY = newY;
    }
}
void moveEnemies() {

    int dx[] = { 0, 0, -1, 1 };
    int dy[] = { -1, 1, 0, 0 };

   
    int direction = rand() % 4;

    int newX = enemyX + dx[direction];
    int newY = enemyY + dy[direction];

    if (gameMap[newY][newX] != '#' &&
        !(newX == playerX && newY == playerY) &&
        !(newX == enemy2X && newY == enemy2Y)) {

        enemyX = newX;
        enemyY = newY;
    }

    
    direction = rand() % 4;

    newX = enemy2X + dx[direction];
    newY = enemy2Y + dy[direction];

    if (gameMap[newY][newX] != '#' &&
        !(newX == playerX && newY == playerY) &&
        !(newX == enemyX && newY == enemyY)) {

        enemy2X = newX;
        enemy2Y = newY;
    }
}
bool checkWin()
{
    return !enemy1Alive && !enemy2Alive;
}

int main() {

    srand(static_cast<unsigned int>(time(0)));

    cout << "Welcome to Tank Game!" << endl;

    DWORD lastEnemyMove = GetTickCount();

    while (true) {

        if (GetTickCount() - lastEnemyMove >= 500) {
            moveEnemies();
            lastEnemyMove = GetTickCount();
        }

        movePlayer();

        if (checkWin()) {
            system("cls");
            cout << "YOU WIN!" << endl;
            cout << "Final score: " << score << endl;
            break;
        }

        drawMap();

        cout << "\nWASD - Move | F - Shoot | Q - Exit" << endl;

        Sleep(30);
    }

    return 0;
}
