#include <conio.h>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>
using namespace std;
int playerLives = 3;
int score = 0;
//
int currentLevel = 1;
// 
const int WIDTH = 20;
const int HEIGHT = 12;
bool bulletActive = false;
int bulletX = 0;
int bulletY = 0;
char bulletDirection = 'd';
//
bool enemyBulletActive = false;
int enemyBulletX = 0;
int enemyBulletY = 0;
char enemyBulletDirection = 'd';
//
bool enemy2BulletActive = false;
int enemy2BulletX = 0;
int enemy2BulletY = 0;
char enemy2BulletDirection = 'd';
//
//
DWORD lastEnemy1Shot = 0;
DWORD lastEnemy2Shot = 0;
//
char gameMap[HEIGHT][WIDTH+1] = {
    "####################",
    "#                  #",
    "#                  #",
    "#    ##      ##    #",
    "#                  #",
    "#          #       #",
    "#                  #",
    "#                  #",
    "#   ##             #",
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
void clearScreen()
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD position = { 0, 0 };
    SetConsoleCursorPosition(console, position);
}
void drawMap() {

   clearScreen();
cout << "LIVES: " << playerLives << endl;
    for (int y = 0; y < HEIGHT; y++) {

        for (int x = 0; x < WIDTH; x++) {

            if (x == playerX && y == playerY) {
                cout << "P";
            }
            else if (bulletActive && x == bulletX && y == bulletY) {
                cout << "*";
            }
           
            
            else if (enemy1Alive && x == enemyX && y == enemyY) {
                cout << "E";

            }
            else if (enemy2Alive && x == enemy2X && y == enemy2Y) {
                cout << "E";
            }

            else if (enemyBulletActive &&
                x == enemyBulletX && y == enemyBulletY)
            {
                cout << "o";
            }
            else if (enemy2BulletActive &&
                x == enemy2BulletX && y == enemy2BulletY)
            {
                cout << "o";
            }
            
            else {
                cout << gameMap[y][x];
            }
            

        }

        cout << endl;
    }   cout << "\nScore: " << score << endl;
    showLevel();

}
void shoot()
{
    if (bulletActive)
        return;

    bulletX = playerX;
    bulletY = playerY;

    bulletDirection = playerDirection;

    if (bulletDirection == 'w') bulletY--;
    if (bulletDirection == 's') bulletY++;
    if (bulletDirection == 'a') bulletX--;
    if (bulletDirection == 'd') bulletX++;

    bulletActive = true;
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
void moveBullet()
{
    if (!bulletActive)
        return;

    if (bulletDirection == 'w') bulletY--;
    if (bulletDirection == 's') bulletY++;
    if (bulletDirection == 'a') bulletX--;
    if (bulletDirection == 'd') bulletX++;

    if (bulletX < 0 || bulletX >= WIDTH ||
        bulletY < 0 || bulletY >= HEIGHT ||
        gameMap[bulletY][bulletX] == '#') {

        bulletActive = false;
        return;
    }

    if (enemy1Alive && bulletX == enemyX && bulletY == enemyY) {
        enemy1Alive = false;
        score += 100;
        bulletActive = false;
        return;
    }

    if (enemy2Alive && bulletX == enemy2X && bulletY == enemy2Y) {
        enemy2Alive = false;
        score += 100;
        bulletActive = false;
        return;
    }
}
void enemyShoot()
{
    if (!enemy1Alive || enemyBulletActive)
        return;

    enemyBulletX = enemyX;
    enemyBulletY = enemyY;

    if (playerX > enemyX)
        enemyBulletDirection = 'd';
    else if (playerX < enemyX)
        enemyBulletDirection = 'a';
    else if (playerY > enemyY)
        enemyBulletDirection = 's';
    else
        enemyBulletDirection = 'w';
    enemyBulletActive = true;
}
void enemy2Shoot()

{
    if (!enemy2Alive || enemy2BulletActive)
        return;

    enemy2BulletX = enemy2X;
    enemy2BulletY = enemy2Y;

    if (playerX > enemy2X)
        enemy2BulletDirection = 'd';
    else if (playerX < enemy2X)
        enemy2BulletDirection = 'a';
    else if (playerY > enemy2Y)
        enemy2BulletDirection = 's';
    else
        enemy2BulletDirection = 'w';

    enemy2BulletActive = true;
}
void moveEnemyBullet()
{
    if (!enemyBulletActive)
        return;

    if (enemyBulletDirection == 'w') enemyBulletY--;
    if (enemyBulletDirection == 's') enemyBulletY++;
    if (enemyBulletDirection == 'a') enemyBulletX--;
    if (enemyBulletDirection == 'd') enemyBulletX++;

    if (enemyBulletX < 0 || enemyBulletX >= WIDTH ||
        enemyBulletY < 0 || enemyBulletY >= HEIGHT ||
        gameMap[enemyBulletY][enemyBulletX] == '#')
    {
        enemyBulletActive = false;
        return;
    }

    if (enemyBulletX == playerX && enemyBulletY == playerY)
    {
        enemyBulletActive = false;
        playerLives--;
        cout << "\nYOU WERE HIT!" << endl;
    }
}
void moveEnemy2Bullet()
{
    if (!enemy2BulletActive)
        return;

    if (enemy2BulletDirection == 'w') enemy2BulletY--;
    if (enemy2BulletDirection == 's') enemy2BulletY++;
    if (enemy2BulletDirection == 'a') enemy2BulletX--;
    if (enemy2BulletDirection == 'd') enemy2BulletX++;

    if (enemy2BulletX < 0 || enemy2BulletX >= WIDTH ||
        enemy2BulletY < 0 || enemy2BulletY >= HEIGHT ||
        gameMap[enemy2BulletY][enemy2BulletX] == '#')
    {
        enemy2BulletActive = false;
        return;
    }

    if (enemy2BulletX == playerX && enemy2BulletY == playerY)
    {
        enemy2BulletActive = false;
        playerLives--;
        cout << "\nYOU WERE HIT!" << endl;
    }
}
int main() {

    srand(static_cast<unsigned int>(time(0)));
    DWORD lastEnemyMove = GetTickCount64();

    while (true) {

        if (GetTickCount64() - lastEnemyMove >= 500) {
            moveEnemies();
            lastEnemyMove = GetTickCount64();
        }
        moveBullet();
        movePlayer();
        DWORD currentTime = GetTickCount64();

        if (currentTime - lastEnemy1Shot >= 2000)
        {
            enemyShoot();
            lastEnemy1Shot = currentTime;
        }

        if (currentTime - lastEnemy2Shot >= 3000)
        {
            enemy2Shoot();
            lastEnemy2Shot = currentTime;
        }

        moveEnemyBullet();
        moveEnemy2Bullet();

        if (checkWin()) {
            system("cls");
            cout << "///////YOU WIN!////////" << endl;
            cout << "Final score: " << score << endl;
            break;
        }
        if (playerLives <= 0)
        {
            system("cls");

            cout << "GAME OVER!" << endl;
            cout << "Final score: " << score << endl;

            break;
        }
        drawMap();

        cout << "\nWASD - Move | F - Shoot | Q - Exit" << endl;

        Sleep(30);
    }

    return 0;
}
