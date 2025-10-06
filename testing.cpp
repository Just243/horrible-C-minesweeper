#include <iostream>
using namespace std;

const int gridSize = 30;
int grid[gridSize][gridSize];
bool game = true;

void init(){
    for(int y = 0; y < gridSize; y++){
        for(int x = 0; x < gridSize; x++){
            if(rand()%8 == 1){
                grid[y][x] = -2;
            } else {
                grid[y][x] = -1;
            }
        }
    }
}

void printGrid(){
    for(int y = 0; y < gridSize; y++){
        char row = y + 'a';
        cout << row << "  ";
        for(int x = 0; x < gridSize; x++){
            if(grid[y][x] < 0){
                cout << "  ";
            } else if (grid[y][x] == 9) {
                cout << " X";
            } else {
                cout << " " << grid[y][x];
            }
        }
        cout << "\n";
    }
    cout << "\n" << "   ";
    for(int x = 0; x < gridSize; x++){
        char col = x + 'a';
        cout << " " << col;
    }
}

bool isMine(int x, int y){
    if(x >= gridSize || x < 0){
        return false;
    }
    if(y >= gridSize || y < 0){
        return false;
    }
    if(grid[y][x] == -2){
        return true;
    }
    return false;
}

int getMineCount(int x, int y){
    int sum = 0;
    sum += isMine(x-1, y-1);
    sum += isMine(x, y-1);
    sum += isMine(x+1, y-1);
    sum += isMine(x-1, y);
    sum += isMine(x+1, y);
    sum += isMine(x-1, y+1);
    sum += isMine(x, y+1);
    sum += isMine(x+1, y+1);
    return sum;
}

void propagate(int x, int y){
    if(x >= gridSize || x < 0){
        return;
    }
    if(y >= gridSize || y < 0){
        return;
    }
    if(grid[y][x] >= 0){
        return;
    }

    if(grid[y][x] == -1){
        grid[y][x] = getMineCount(x, y);
    }

    if(grid[y][x] == 0){
        propagate(x + 1, y);
        propagate(x - 1, y);
        propagate(x, y + 1);
        propagate(x, y - 1);
    }
    return;
}

void testPoint(int x, int y, bool force, bool type){
    if(x >= gridSize || x < 0){
        cout << "x coordinate out of range\n";
        return;
    }

    if(y >= gridSize || y < 0){
        cout << "y coordinate out of range\n";
        return;
    }

    if(force){
        while(getMineCount(x, y) != 0){
            init();
        }
    }

    if(grid[y][x] >= 0){
        cout << "already explored tile\n";
        return;
    }

    if(type){
        if(grid[y][x] == -2){
            cout << "THAT WAS A MINE YOU DUMBASS";
            game = false;
            return;
        }
        if(grid[y][x] == -1){
            propagate(x, y);
        }
    } else {
        if(grid[y][x] != -2){
            cout << "THAT WAS A TILE YOU DUMBASS";
            game = false;
            return;
        }
        grid[y][x] = 9;
    }
}

int main(){
    init();

    int tests = 0;

    while(game){
        printGrid();
        cout << "\n\nTest or Flag (t or f)\n";
        cout << "Input coordinates like so: x y\n";
        char in;
        cin >> in;
        char input[2];
        cin >> input[0];
        cin >> input[1];
        if(in == 't' || in == 'f'){
            testPoint(input[0] - 'a', input[1] - 'a', tests == 0, in == 't');
        } else {
            cout << "dumbass";
        }
        cout << "\n";
        tests++;
    }
    return 0;
}