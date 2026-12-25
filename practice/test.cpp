// Compile this file alone. The game has its own main function.
#define main gameMain
#ifdef BASELINE
#include "baseline/Task3.cpp"
#else
#include "../Task3/Task3.cpp"
#endif
#undef main

#include <fstream>
#include <queue>

static_assert(mapSize == 15, "These checks target the 15x15 game.");

bool validMap(const char (&maze)[mapSize][mapSize]) {
    int chests = 0, monsters = 0, exits = 0;
    for (int y = 0; y < mapSize; ++y) {
        for (int x = 0; x < mapSize; ++x) {
            char cell = maze[y][x];
            bool border = x == 0 || y == 0 || x == mapSize - 1 || y == mapSize - 1;
            if (border && cell != '#') return false;
            chests += cell == 'C';
            monsters += cell == 'M';
            exits += cell == 'E';
        }
    }
    if (chests != 2 || monsters != 2 || exits != 1 ||
        maze[1][1] != '.' || maze[13][13] != 'E') return false;

    // Closed borders guarantee that all neighbors of a queued cell are in bounds.
    bool seen[mapSize * mapSize] = {};
    queue<int> q;
    q.push(16);
    seen[16] = true;
    while (!q.empty()) {
        int k = q.front();
        q.pop();
        for (int delta : {1, -1, mapSize, -mapSize}) {
            int i = k + delta;
            if (!seen[i] && maze[i / mapSize][i % mapSize] != '#') {
                seen[i] = true;
                q.push(i);
            }
        }
    }
    return seen[208];
}

int main(int argc, char** argv) {
    if (argc != 2) {
        cerr << "Usage: test output.bin\n";
        return 2;
    }
    ofstream output(argv[1], ios::binary);
    for (int seed = 1; seed <= 1000; ++seed) {
        srand(seed);
        char maze[mapSize][mapSize];
        generateMaze(maze);
        for (int i = 0; i < 2; ++i) {
            placeObject(maze, 'C');
            placeObject(maze, 'M');
        }
        if (!validMap(maze)) {
            cerr << "Invalid map for seed " << seed << '\n';
            return 1;
        }
        for (const auto& row : maze) output.write(row, sizeof row);
    }
    output.close();
    if (!output) {
        cerr << "Cannot write " << argv[1] << '\n';
        return 2;
    }
    cout << "1000 maps OK\n";
}
