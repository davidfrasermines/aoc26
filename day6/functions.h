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

pair<int, int> changeDirection(pair<int, int> currentDirection);

pair<int, unordered_set<int>> extractIntegersFromLine(string line);

unordered_map<int, unordered_set<int>> prase_lines_into_map(vector<string> lines);

int find_starting_point(unordered_map<int, unordered_set<int>> lightsGrid);

int next_starting_point(unordered_map<int, unordered_set<int>> lightsGrid, int startingPoint);

void assign_coords_along_perimeter(vector<int> perimeter, unordered_map<int, unordered_set<int>> lightsGrid, unordered_map<int, pair<int, int>> &coords);

pair<unordered_set<int>,vector<int>> get_outer_perimiter(unordered_map<int, unordered_set<int>> lightsGrid, int startingPoint);

void remove_outer_perimeter(unordered_map<int, unordered_set<int>> &lightsGrid, unordered_set<int> perimeter);

bool vec_find_int(vector<int> v);

pair<int, int> getGridShift(pair<int, int> a, pair<int, int> b);

void applyConstantShift(pair<int, int> shift, unordered_map<int, pair<int, int>> &coords);

pair<bool, bool> determineTransform(pair<int, int> actualPointB, pair<int, int> expectedPointB);
