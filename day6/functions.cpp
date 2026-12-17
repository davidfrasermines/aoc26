#include <vector>
#include <iostream>
#include <utility>
#include <fstream>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <bits/stdc++.h> // is this real
#include <cmath>

const int EDGE = 2;
const int CORNER = 3;
const int ORIGIN = 4;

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

unordered_map<int, unordered_set<int>> prase_lines_into_map(vector<string> lines) {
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

int find_starting_point(unordered_map<int, unordered_set<int>> lightsGrid) {
	int lightType;
	int startingPointID;
	
	for (auto light : lightsGrid) {
		if (lightsGrid.size() == 1) {
			return light.first;
		}
		unordered_set<int> connections = light.second;
		lightType = connections.size();
		if (lightType == EDGE) {
			startingPointID = light.first;
			break;
		}
	}
	return startingPointID;
}

int next_starting_point(unordered_map<int, unordered_set<int>> lightsGrid, int startingPoint) {
	unordered_set<int> connections = lightsGrid.at(startingPoint);
	optional<int> nextStartingPointID; 
	
	for (int oneOverId : connections) {
		unordered_set<int> oneOver = lightsGrid.at(oneOverId);
		for (int nestedConnection : oneOver) {
			int nestedConnectionType = lightsGrid.at(nestedConnection).size();
			if (nestedConnectionType == ORIGIN) {
				nextStartingPointID = nestedConnection;
				break;
			}
		}
		break;
	}
	if (nextStartingPointID == nullopt) {
		return -1;
	} else {
		return *nextStartingPointID;
	}
}

//helper
bool vec_find_int(vector<int> v, int i) {
	auto it = find(v.begin(), v.end(), i);
	return it == v.end();
}

pair<unordered_set<int>,vector<int>> get_outer_perimiter(unordered_map<int, unordered_set<int>> lightsGrid, int startingPoint) {
	unordered_set<int> perimeter;
	int currentID = startingPoint;
	int previousID = startingPoint;
	unordered_set<int> connections = lightsGrid.at(startingPoint);
	vector<int> perimeterInOrder;
	
	if (connections.size() == 0) {
		return {}; // can i do this?
	} else {
		perimeter.insert(currentID);
		if (vec_find_int(perimeterInOrder, currentID)) {
			perimeterInOrder.push_back(currentID);
		}
	}
	for (int oneOverId : connections) {
		unordered_set<int> oneOver = lightsGrid.at(oneOverId);
		currentID = oneOverId;
		perimeter.insert(currentID);
		if (vec_find_int(perimeterInOrder, currentID)) {
			perimeterInOrder.push_back(currentID);
		}
		break;
	}
	while (currentID != startingPoint) {
		for(int id : lightsGrid.at(currentID)) { 
			if (id == previousID) {
				continue;
			}
			else if (lightsGrid.at(id).size() == 4) {
				continue;
			} else {
				perimeter.insert(currentID);
				if (vec_find_int(perimeterInOrder, currentID)) {
					perimeterInOrder.push_back(currentID);
				}
				previousID = currentID;
				currentID = id;
				break;
			}
		}
	}
	pair<unordered_set<int>,vector<int>> perimeters = {perimeter, perimeterInOrder};
	return perimeters;
}

void remove_outer_perimeter(unordered_map<int, unordered_set<int>> &lightsGrid, unordered_set<int> perimeter) {
	unordered_map<int, unordered_set<int>> eraseList = {};
	
	for (int id : perimeter) {
		for (int connection : lightsGrid.at(id)) {
			if (lightsGrid.at(connection).size() == 4) {
				eraseList[connection].insert(id);
			}
		}
	}
	for (auto to_erase : eraseList) {
		for (auto id_to_erase : to_erase.second) {
			lightsGrid.at(to_erase.first).erase(id_to_erase);
		}
	}
	for (int id : perimeter) {
		lightsGrid.erase(id);
	}
}

// PART TWO SOLUTION

//helper function
pair<int, int> change_direction(pair<int, int> currentDirection) {
	pair<int, int> right = {1, 0};
	pair<int, int> down = {0, 1};
	pair<int, int> left = {-1, 0};
	pair<int, int> up = {0, -1};
	if (currentDirection == right) {
		return down;
	}
	else if (currentDirection == down) {
		return left;
	}
	else if (currentDirection == left) {
			return up;
	} else {
		cerr << "switch statement found no cases in change_direction" << endl;
		return {-666,-666};
	}
}

// function assign coords along perimeter 
// vars:
// @perimeter - set of integers (lightID)
// @lightsGrid - map integers (lightID) to their connections (set of lightIDs)
// @coords [by reference] - map of integers (lightID) to their coordinates on the grid (pair of <int x,int y>)
// return void

void assign_coords_along_perimeter(vector<int> perimeter, unordered_map<int, unordered_set<int>> lightsGrid, unordered_map<int, pair<int, int>> &coords) {
	// lets just see if it builds
	//perimeter = {};
	//lightsGrid = {};
	//coords = {};
	pair<int, int> direction = {1,0};
	pair<int, int> currentPosition = {0,0};
	for (size_t i=0; i<perimeter.size(); i++) {
		int currentLightID = perimeter.at(i);
		int lightType = lightsGrid.at(currentLightID).size();
		if (i == 0) {
			coords[currentLightID] = {0, 0};
			continue;
		} else {
			currentPosition.first += direction.first;
			currentPosition.second += direction.second;
			coords[currentLightID] = currentPosition;
		}
		if (lightType == EDGE) {
			direction = change_direction(direction);
		}
	}
}

// function determine constant shift (delta x, delta y) with respect to point 1
// vars: 
// @point1_expected - pair of integers (expected x, expected y)
// @point1_actual - pair of integers (actual x, actual y)
// return delta of point1_expected and point1_actual (expected x - actual x, expected y - actual y) e.g (1, 3) (5, -1) -> (4, -4)
pair<int, int> getGridShift(pair<int, int> a, pair<int, int> b) {
	int deltaX = b.first - a.first;
	int deltaY = b.second - a.second;
	pair<int, int> delta = {deltaX, deltaY};
	return delta;
}

// function apply constant shift (delta x, delta y) to every point in the grid
// vars:
// @delta - pair of integers (delta x, delta y)
// @coords [by reference] - map of integers (lightID) to their coordinates on the grid (pair of <int x,int y>)
// return void
void applyConstantShift(pair<int, int> shift, unordered_map<int, pair<int, int>> &coords) {
	for (auto vertex : coords) {
		coords.at(vertex.first).first += shift.first;
		coords.at(vertex.first).second += shift.second;
	}
}

// function determine if we need to apply either an x or y axis reflection on the grid by comparing actual point_1 with expected point_2 & point_3
// vars:
// @point1 -  pair of integers (x, y)
// @point(2 or 3)_actual -  pair of integers (x actual, y actual) --> not point1 because we've forced it correct by this point
// @point(2 or 3)_expected - pair of integers (x expected, y expected)
// calculate:
// @point1 -> @point(2 or 3)_actual delta
// @point1 -> @point(2 or 3)_expected delta
// if delta_actual.x = -1 * delta_expected.x (we need to transform our grid accross the y axis)
// if delta_actual.y = -1 * delta_expected.x (we need to transform our grid accross the y axis)
// return pair <bool transform x, bool transfrom y>
pair<bool, bool> determineTransform(pair<int, int> actualPointB, pair<int, int> expectedPointB) {
	pair<bool, bool> shouldTransform = {false, false};
	actualPointB = {0, 0};
	expectedPointB = {0, 0};
	return shouldTransform;
}

// function apply grid transformation
// vars:
// @coords [by reference] - map of integers (lightID) to their coordinates on the grid (pair of <int x,int y>)
// @transformation - pair <bool transform x, bool transfrom y>
// calculate:
// if transform x : swap the sign ( *-1 ) of every point in the darn grid
// if transform y : swap the sign ( *-1 ) of every point in the darn grid
// return void

// function get coords
// vars:
// @coords - map of integers (lightID) to their coordinates on the grid (pair of <int x,int y>)
// @lightID - integer representing lights key in the map
// return - pair<int x, int y>
