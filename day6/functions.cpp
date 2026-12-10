#include <vector>
#include <iostream>
#include <utility>
#include <fstream>
#include <optional>

// read_lights(&vector<)
const int EDGE = 2;
const int CORNER = 3;
const int ORIGIN = 4;

using namespace std;

void read_inputfile(string filename) {
	ifstream inFile(filename);
	char c;
	while (inFile.get(c)) {
		cout << c;
	}
	cout << endl;
}