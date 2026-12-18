#pragma once
#include <vector>
#include <iostream>
#include <utility>
#include <fstream>
#include <unordered_map>
#include <unordered_set>

using namespace std;

const int CORNER = 2;
const int EDGE = 3;
const int INTERNAL = 4;

pair<int, unordered_set<int>> extractIntegersFromLine(string line);

unordered_map<int, unordered_set<int>> parse_lines_into_map(vector<string> lines);
