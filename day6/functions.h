#pragma once
#include <vector>
#include <iostream>
#include <utility>
#include <fstream>
#include <unordered_map>
#include <unordered_set>
#include <bits/stdc++.h>
#include <cmath>

using namespace std;

const int CORNER = 2;
const int EDGE = 3;
const int INTERNAL = 4;

struct Corner {
	int id;
	int left;
	int right;
};

struct Lights {
	unordered_map<int, unordered_set<int>> map;
    unordered_map<int, pair<int, int>> coords;
	unordered_set<int> seen = {};
	vector<int> order = {};
};

struct Light {
    int id;
    unordered_set<int> connections;
};

Light extractIDsFromLine(string line);

Lights parse_lines_into_map(vector<string> lines);

void find_order(Lights &lights, int cornerLight, int pickNext, int squareLength);

void assign_coords(Lights &lights, int squareLength);