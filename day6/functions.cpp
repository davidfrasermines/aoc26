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

unordered_map<int, unordered_set<int>> prase_lines_into_map(vector<string> lines) { //does the vector need to be a set
	unordered_map<int, unordered_set<int>> inMap;
	pair<int, unordered_set<int>> extractedIntegers;
	
	for (size_t i=0; i<lines.size(); i++) {
		extractedIntegers = extractIntegersFromLine(lines.at(i));
		inMap[extractedIntegers.first].insert(extractedIntegers.second.begin(), extractedIntegers.second.end());
		for (int id : extractedIntegers.second) {
			inMap[id].insert(extractedIntegers.first); // does this work, it does what the helly :3
		}
	}
	
	return inMap;
}
// FIND STARTING point (this function first)

int find_starting_point(unordered_map<int, unordered_set<int>> lightsGrid) {
	int lightType;
	int startingPointID;
	for (auto light : lightsGrid) {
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
	// I should have made this fail first, i don't even have a test written yet :)
	// something is def broken with this function
	unordered_set<int> connections = lightsGrid.at(startingPoint);
	int nextStartingPointID; 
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
	return nextStartingPointID;
}

// is this the hardest part, surely
// unordered_set is such a bad data structure for this part
unordered_set<int> get_outer_perimiter(unordered_map<int, unordered_set<int>> lightsGrid, int startingPoint) {
	unordered_set<int> perimiter;
	int currentID = startingPoint;
	int previousID = startingPoint;
	
	// I'm going to end up repeating myself but it makes it easier in my head if I just do first itteration out of the loop
	unordered_set<int> connections = lightsGrid.at(startingPoint);
	if (connections.size() == 0) {
		return {}; // can i do this?
	} else {
		perimiter.insert(currentID);
	}
	
	// this is first itteration okay good
	for (int oneOverId : connections) {
		unordered_set<int> oneOver = lightsGrid.at(oneOverId);
		currentID = oneOverId;
		perimiter.insert(currentID);
		break;
	}
	
	// comments reflect a struggle with inner for loop not stopping when expected and changing the set we are itterating over mid loop
	// makes it look like lights.at(currentID) is mysteriously not changing
	while (currentID != startingPoint) {
		// connections = lightsGrid.at(currentID); // what in the sam hell
												// this value isn't updating BUT how is that possible
												// I type lightsGrid.at(currentID) in debugger, it say the correct value
												// yet something else is stored in connections (what it previously was before re-assignment)
		for(int id : lightsGrid.at(currentID)) { // idk man
			if (id == previousID) {
				continue;
			}
			else if (lightsGrid.at(id).size() == 4) {
				continue;
			} else {
				perimiter.insert(currentID);
				previousID = currentID;
				currentID = id;
				break; // THIS, oh god that was weird ... remove this line for FUN Bug :)
			}
		}
	}
	
	return perimiter;
	
}

// then remove outer perimiter
unordered_set<int> remove_outer_perimiter(unordered_map<int, unordered_set<int>> &lightsGrid, unordered_set<int> perimiter, int startingPoint) {
	// get first item in perimiter
	// check its connections for visited values
	// on HIT, remove the connection
	// maybe we can return a list of items we removed for the test
	
	// handle unused variable warnings for sanity:
	if (lightsGrid.at(1).size() == 0) { cout << "who cares" << endl; }
	if (perimiter.size() == 0) { cout << "who cares" << endl; }
	if (startingPoint == -1) { cout << "who cares" << endl; }
	//make the test fail first, then implement
	unordered_set<int> failure = {};
	return failure;
}

// REMOVE OUTER perimiter
// maintain set of visited lights for unit testing
// return visited lights and next starting point (Which was an origin) // two seperate functions maybe
// maybe also modify the Lights map to remove connections as we go:
	// if its an origin, (handle that case if its the first origin), then that map[originLight].erase(currentLightID)
// while (nextLight != startingPoint)
	// for Lights<int> in LightsMap.at(currentLightID)
	// if Lights . size() == EDGE | CORNER currentLightID = that lights ID, if its an ORIGIN (bad name i know - not a edge or corner) 
		// and its the first ORIGIN, then next While Loop with that origin 

// FIND MIDDLE

// todo

// Given a Map find a starting point (CORNER) 
// Traverse along Edges and Corners Until we are back and the starting point
// After first movement (initial Corner to first encountered Edge) determine the next loops starting point 

// what functions and their return values

// take in something like inMap above and return a starting point <int> Light ID 

// next function





// yeah okay so what functions should i do in what order

// function: find starting point takes in a MAP and returns the first EDGE encountered. Returns MIDDLE if MAP has 1 item with no connections (redunt)
// function that takes in MAP by value
	// it modifies the Map
	// it returns the visited Lights representing the outer perimiter of the grid
	// returns the next light to visit : the light one over and one down from the EDGE we start at

// then another function will be like
// While(starting point = findStartingPoint(map) != MIDDLE)
	
// FIND STARTING point (this function first)
// REMOVE OUTER perimiter
// FIND MIDDLE