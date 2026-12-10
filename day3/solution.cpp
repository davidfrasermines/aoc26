#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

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
           if (tree_grid[y][x] == '#') {
               for (int i=x+1; i<tree_grid_length; i++) {
                   if(tree_grid[y][i] == '#') {
                       int square_side = i-x;
                       if (y+square_side < tree_grid_height) {
                           if (tree_grid[y+square_side][x] == '#' && tree_grid[y+square_side][x+square_side] == '#') {
//                               cout << x << ", " << y << " || " << square_side << endl;
                               confirmed_squares++;
                           }
                       }
                   }
               }
           }
       }
    }

    cout << "confirmed squares: " << confirmed_squares << endl;

    return 0;
}
