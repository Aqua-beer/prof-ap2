
#include <iostream>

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

int main() {

    cout << "====================" << endl;
    cout << "     TANK GAME      " << endl;
    cout << "====================" << endl;

    cout << "Welcome to Tank Game!" << endl;

    return 0;
}
