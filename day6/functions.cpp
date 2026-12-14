#include <vector>
#include <iostream>
#include <utility>
#include <fstream>
#include <optional>
#include <unordered_map>
#include <unordered_set>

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

unordered_set<int> get_outer_perimiter(unordered_map<int, unordered_set<int>> lightsGrid, int startingPoint) {
	unordered_set<int> perimiter;
	int currentID = startingPoint;
	int previousID = startingPoint;
	unordered_set<int> connections = lightsGrid.at(startingPoint);
	
	if (connections.size() == 0) {
		return {}; // can i do this?
	} else {
		perimiter.insert(currentID);
	}
	for (int oneOverId : connections) {
		unordered_set<int> oneOver = lightsGrid.at(oneOverId);
		currentID = oneOverId;
		perimiter.insert(currentID);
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
				perimiter.insert(currentID);
				previousID = currentID;
				currentID = id;
				break;
			}
		}
	}
	return perimiter;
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

// What to do What to do

// Probably want some recursive function that follows the connections of the Known coordinates ... ahh but direction
// What are the types of the given points
// 
