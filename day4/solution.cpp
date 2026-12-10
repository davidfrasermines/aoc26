#include <iostream>
#include <vector>
#include <fstream>
#include <set>

using namespace std;

int find_smallest_pattern(string &barcode) {
    int pattern_size = -1;
    bool found = false;
    int barcode_size = static_cast<int>(barcode.size());

    for (int i=0; i<barcode_size; i++) {
        if (found) { break; }
        for (int j=0; j<barcode_size; j++) {
            if (barcode[j] != barcode[j%(i+1)]) {
                break;
            }
            if (j == barcode_size-1) {
                found = true; 
                pattern_size = i+1;
            }
        }
    }
    if (pattern_size == -1) {
        cerr << "Failed to find a pattern_size" << endl;
    }
    return pattern_size;
}

vector<string> find_possible_barcodes(string barcode) {
    set<char> colors;
    vector<string> barcodes;

    int barcode_size = static_cast<int>(barcode.size());

    for(int i=0; i<barcode_size; i++) {
        colors.insert(barcode[i]);
    }

    colors.erase('?');

    if(colors.empty()) {
        barcodes = {barcode};
        return barcodes;
    }

    for(int i=0; i<barcode_size; i++) {
        if (i == 0) {
            if (barcode.at(i) != '?') {
                string code = "";
                code += barcode.at(i);
                barcodes.push_back(code);
            }
            else {
                for(auto color : colors) {
                    string code = "";
                    code += color;
                    barcodes.push_back(code);
                }
            }
        }
        else if (barcode.at(i) != '?') {
            int barcodes_size = static_cast<int>(barcodes.size()); 
            for(int j=0; j<barcodes_size; j++) {
                barcodes.at(j) += barcode.at(i);
            }
        }
        else {
            vector<string> barcodes_temp;
            for(auto color : colors) {
                int barcodes_size = static_cast<int>(barcodes.size()); 
                for(int i=0; i<barcodes_size; i++) {
                    string code = barcodes.at(i) + color;
                    barcodes_temp.push_back(code);
                }
            }
            barcodes = barcodes_temp;
        }
    }

    return barcodes;
}

int main(int argc, char** argv) {
    int total = 0;
    string barcode;
    argc = 2;
    ifstream inFile("example.txt");
    // ifstream inFile(argv[1]);

    // FILE ERROR  CHECKS
    if (argc != 2) {
        cout << "What are you doing guy?" << endl;
    }
    if(inFile) {
        cout << "good job i'm proud of you!" << endl;
    } else {
        cout << "broski, you can't even open a file ;(" << endl;
    }
    //



    while(getline(inFile, barcode)) {
        vector<string> possible_barcodes = find_possible_barcodes(barcode);
        int smallest_pattern = -1;
        for (auto code : possible_barcodes) {
            if(smallest_pattern == -1) smallest_pattern = find_smallest_pattern(code);
            else {
                if(find_smallest_pattern(code) < smallest_pattern) smallest_pattern = find_smallest_pattern(code);
            }
        }
        total += smallest_pattern;
    }
    cout << "sum of pattern lengths: " << total << endl;


    return 0;
}
