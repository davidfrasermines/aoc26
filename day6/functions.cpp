#include <vector>
#include <iostream>
#include <utility>
#include <fstream>
#include <unordered_map>
#include <unordered_set>
#include <bits/stdc++.h> // is this real
#include <cmath>

const int CORNER = 2;
const int EDGE = 3;
const int INTERNAL = 4;

using namespace std;

pair<int, unordered_set<int>> extractIntegersFromLine(string line) {
	unordered_set<int> value;
	string int_substr = "";
	string key_substr = "";
	int key;
	int substr_toi;
	bool isKey = true;
	
	for (size_t i=0; i<line.size(); i++) {
		char c = line.at(i);
		if (c == '-') {
			key = stoi(key_substr);
			isKey = false;
		}
		else if (c == ',') {
			substr_toi = stoi(int_substr);
			value.insert(substr_toi);
			int_substr = "";
		}
		else if (c == '\n') {
			substr_toi = stoi(int_substr);
			value.insert(substr_toi);
			int_substr = "";
		} else if (isKey) {
			key_substr += c;
		} else {
			int_substr += c;
		}
	}
	
	pair<int, unordered_set<int>> extracted = {key,value};
	return extracted;	
}

unordered_map<int, unordered_set<int>> parse_lines_into_map(vector<string> lines) {
	unordered_map<int, unordered_set<int>> inMap;
	pair<int, unordered_set<int>> extractedIntegers;
	
	for (size_t i=0; i<lines.size(); i++) {
		extractedIntegers = extractIntegersFromLine(lines.at(i));
		inMap[extractedIntegers.first].insert(extractedIntegers.second.begin(), extractedIntegers.second.end());
		for (int id : extractedIntegers.second) {
			inMap[id].insert(extractedIntegers.first);
		}
	}
	return inMap;
}