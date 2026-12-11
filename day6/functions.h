#pragma once
#include <vector>
#include <iostream>
#include <utility>
#include <fstream>
#include <optional>
#include <unordered_map>
#include <unordered_set>

// read_lights(&vector<)
const int EDGE = 2;
const int CORNER = 3;
const int ORIGIN = 4;

using namespace std;

pair<int, unordered_set<int>> extractIntegersFromLine(string line);

unordered_map<int, unordered_set<int>> prase_lines_into_map(vector<string> lines);