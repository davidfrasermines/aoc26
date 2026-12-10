#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

int count_squares(int x, int y, int square_length, const vector<vector<char>>& tree_grid) {
    int x1 = x;
    int y1 = y;
    int x2 = x + square_length;
    int y2 = y;
    int x3 = x + square_length;
    int y3 = y + square_length;
    int x4 = x;
    int y4 = y + square_length;
    int count = 0;

    for (int i=0; i<square_length; i++) {
        if (tree_grid[y1][x1+i] != '#') { continue; }
        if (tree_grid[y2+i][x2] != '#') { continue; }
        if (tree_grid[y3][x3-i] != '#') { continue; }
        if (tree_grid[y4-i][x4] != '#') { continue; }
        count++;
    }
    return count;
}

int main() {
    vector<vector<char>> tree_grid;
    vector<char> tree_row;
    ifstream inFile("input.txt");
    char position;
    
    while(inFile.get(position)) {
        if (position == '\n') {
            tree_grid.push_back(tree_row);
            tree_row.clear();
        }
        else {
            tree_row.push_back(position);
        }
    }

    int tree_grid_length = tree_grid.at(0).size();
    int tree_grid_height = tree_grid.size();
    int confirmed_squares = 0;

    for (int y=0; y < tree_grid_height; y++) {
       for (int x=0; x < tree_grid_length; x++) {
           for (int k=1; x+k < tree_grid_length && y+k < tree_grid_height; k++) {
               confirmed_squares += count_squares(x,y,k,tree_grid);
           }
       }
    }

    cout << "confirmed squares: " << confirmed_squares << endl;

    return 0;
}
