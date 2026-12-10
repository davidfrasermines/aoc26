#include <iostream>
#include <fstream>
#include <unordered_map>
#include <cmath>

using namespace std;

int main() {
    ifstream inFile("input.txt");
    unordered_map<char, int> char_map = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };

    char color;
    int distance = 0;
    int a = 0;

    while(inFile >> color) {
        int b = char_map[color];
        cout << "a: " << a << ", b: " << b << " ";
        if (a < b) {
            cout << b-a << endl;
            distance += b-a;
        } else if (a > b) {
            cout << 6 - abs(b-a) << endl;
            distance += 6 - abs(b-a);
        }
        else {
            cout << 6 << endl;
            distance += 6;
        }
        a = b;
    }

    cout << "distance: " << distance << endl;
    return 0;
}
