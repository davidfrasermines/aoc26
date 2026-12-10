#include <iostream>
#include <fstream>
#include <unordered_map>
#include <cmath>

using namespace std;

int main() {
    ifstream inFile("input.txt");
    unordered_map<char, int> char_map;
    char color;

    while(inFile >> color) {
        char_map[color]++;
    }

    int distance = 0;
    distance += char_map['r']*6;
    distance += (char_map['v']-1)*6+5;
    distance += (char_map['g']-1)*6+4;
    distance += (char_map['y']-1)*6+5;
    distance += (char_map['o']-1)*6+5;


    cout << "distance: " << distance << endl;
    return 0;
}
