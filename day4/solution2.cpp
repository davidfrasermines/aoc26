#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

int main() {

    ifstream inFile("example.txt");
    vector<char> barcode;
    vector<char> stamp_wheel;
    char c;
    bool found = false;
    int smallest_pattern_size;

    while(inFile.get(c)) {
        if (c != '\n')
            barcode.push_back(c);
    }

    for(size_t stamp_wheel_size = 1; stamp_wheel_size <= barcode.size(); stamp_wheel_size++) {
        if (found) {
            break;
        }
        stamp_wheel.clear();
        for(size_t i=0; i < stamp_wheel_size; i++) {
            stamp_wheel.push_back(barcode.at(i));
        }
        for(size_t barcode_index = 0; barcode_index < barcode.size(); barcode_index++) {
            if (barcode[barcode_index] == '?') {
                1 == 1;
            }
            else if (stamp_wheel[barcode_index % stamp_wheel_size] == '?') {
                stamp_wheel[barcode_index % stamp_wheel_size] = barcode[barcode_index];
            }
            else if (barcode[barcode_index] != stamp_wheel[barcode_index % stamp_wheel_size]) {
                break;
            }
            if (barcode_index == barcode.size() - 1) {
                found = true;
                smallest_pattern_size = stamp_wheel_size;
            }
        }
    }

    cout << "what's up my guy: " << smallest_pattern_size << endl;;

    return 0;
}
