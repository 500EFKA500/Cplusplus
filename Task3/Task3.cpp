#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <clocale>
using namespace std;

const int mapSize = 15;

int Random(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void generateMaze(char maze[][mapSize]) {
    for (int y = 0; y < mapSize; y++) {
        for (int x = 0; x < mapSize; x++) {
            maze[y][x] = '#';
        }
    }

    // Only odd coordinates are pushed, once per cell.
    constexpr int side = (mapSize - 1) / 2;
    int pathX[side * side];
    int pathY[side * side];
    int current = 0;
    pathX[current] = 1;
    pathY[current] = 1;
    maze[1][1] = '.';

    const int moveX[4] = {0, 0, -1, 1};
    const int moveY[4] = {-1, 1, 0, 0};

    while (current >= 0) {
        int x = pathX[current];
        int y = pathY[current];
        int directions[4];
        int count = 0;

        for (int direction = 0; direction < 4; direction++) {
            int nextX = x + moveX[direction] * 2;
            int nextY = y + moveY[direction] * 2;

            if (nextX > 0 && nextX < mapSize - 1 &&
                nextY > 0 && nextY < mapSize - 1 && maze[nextY][nextX] == '#') {
                directions[count] = direction;
                count++;
            }
        }
        
        if (count == 0) {
            current--;
            continue;
        }
        
        int direction = directions[Random(0, count - 1)];
        int nextX = x + moveX[direction] * 2;
        int nextY = y + moveY[direction] * 2;
        maze[y + moveY[direction]][x + moveX[direction]] = '.';
        maze[nextY][nextX] = '.';

        current++;
        pathX[current] = nextX;
        pathY[current] = nextY;
    }

    maze[mapSize - 2][mapSize - 2] = 'E';
}

void placeObject(char maze[][mapSize], char object) {
    while (true) {
        int x = Random(1, mapSize - 2);
        int y = Random(1, mapSize - 2);

        if (maze[y][x] == '.' && (x != 1 || y != 1)) {
            maze[y][x] = object;
            return;
        }
    }
}

void printMaze(char maze[][mapSize], int playerX, int playerY) {
    for (int y = 0; y < mapSize; y++) {
        for (int x = 0; x < mapSize; x++) {
            if (x == playerX && y == playerY) {
                cout << 'P';
            }
            else {
                cout << maze[y][x];
            }
        }
        cout << "\n";
    }
}

int main() {
    setlocale(LC_ALL, "ru-Ru.utf-8");
    srand(static_cast<unsigned int>(time(nullptr)));

    char maze[mapSize][mapSize];
    generateMaze(maze);

    for (int i = 0; i < 2; i++) {
        placeObject(maze, 'C');
        placeObject(maze, 'M');
    }

    int playerX = 1;
    int playerY = 1;
    int steps = 0;

    cout << "P - игрок, # - стена, C - сундук, M - противник, E - выход\n";
    cout << "Движение: WASD и Enter. 0 - выйти.\n";
    printMaze(maze, playerX, playerY);

    while (true) {
        cout << "Шагов: " << steps << ". Ваш ход: ";
        string action;
        if (!(cin >> action) || action == "0") {
            return 0;
        }

        int nextX = playerX;
        int nextY = playerY;

        if (action == "w" || action == "W") {
            nextY--;
        }
        else if (action == "s" || action == "S") {
            nextY++;
        }
        else if (action == "a" || action == "A") {
            nextX--;
        }
        else if (action == "d" || action == "D") {
            nextX++;
        }
        else {
            cout << "Неверная команда\n";
            continue;
        }

        if (maze[nextY][nextX] == '#') {
            cout << "Там стена\n";
            continue;
        }

        playerX = nextX;
        playerY = nextY;
        steps++;

        if (maze[playerY][playerX] == 'E') {
            cout << "Ты нашёл выход! Шагов: " << steps << "\n";
            return 0;
        }
        else if (maze[playerY][playerX] == 'C') {
            cout << "Ты нашёл сундук\n";
            maze[playerY][playerX] = '.';
        }
        else if (maze[playerY][playerX] == 'M') {
            cout << "Ты встретил противника\n";
        }

        printMaze(maze, playerX, playerY);
    }

    return 0;
}
