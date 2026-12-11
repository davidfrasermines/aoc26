#include <vector>
#include <iostream>
#include <utility>
#include <fstream>
#include <optional>
#include <unordered_map>

// read_lights(&vector<)
const int EDGE = 2;
const int CORNER = 3;
const int ORIGIN = 4;

using namespace std;

vector<int> extractIntegersFromLine(string line) {
	vector<int> lightsParsed;
	string int_substr = "";
	int substr_toi;
	for (size_t i=0; i<line.size(); i++) {
		char c = line.at(i);
		if (c == '-') {
			substr_toi = stoi(int_substr);
			lightsParsed.push_back(substr_toi);
			int_substr = "";
		}
		else if (c == ',') {
			substr_toi = stoi(int_substr);
			lightsParsed.push_back(substr_toi);
			int_substr = "";
		}
		else if (c == '\n') {
			substr_toi = stoi(int_substr);
			lightsParsed.push_back(substr_toi);
			int_substr = "";
		} else {
			cout << c << endl;
			int_substr += c;
		}
	}

	return lightsParsed;	
}

unordered_map<int, vector<int>> prase_lines_into_map(vector<string> lines) {
	lines = {};
	unordered_map<int, vector<int>> v;
	// "1,2,3";
	// "55-7,666,2";
	// line2 += '\n';
	// v = {
		// {1, {2,3}},
		// {2, {1,55}},
		// {3, {1}},
		// {55, {7,666,2}},
		// {7, {55}},
		// {666, {55}},
	// };
	return v;
}