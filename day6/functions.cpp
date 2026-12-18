#include <vector>
#include <iostream>
#include <utility>
#include <fstream>
#include <unordered_map>
#include <unordered_set>
#include <bits/stdc++.h>
#include <cmath>

const int CORNER = 2;
const int EDGE = 3;
const int INTERNAL = 4;

using namespace std;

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

Light extractIDsFromLine(string line) {
	unordered_set<int> ids;
	string int_substr = "";
	string id_substr = "";
	int id;
	int substr_toi;
	bool isID = true;
	
	for (size_t i=0; i<line.size(); i++) {
		char c = line.at(i);
		if (c == '-') {
			id = stoi(id_substr);
			isID = false;
		}
		else if (c == ',') {
			substr_toi = stoi(int_substr);
			ids.insert(substr_toi);
			int_substr = "";
		}
		else if (c == '\n') {
			substr_toi = stoi(int_substr);
			ids.insert(substr_toi);
			int_substr = "";
		} else if (isID) {
			id_substr += c;
		} else {
			int_substr += c;
		}
	}
	
	Light light;
	light.id = id;
	light.connections = ids;
	return light;	
}

 Lights parse_lines_into_map(vector<string> lines) {
	Lights lights;	
	Light light;
	
	for (size_t i=0; i<lines.size(); i++) {
		light = extractIDsFromLine(lines.at(i));
		lights.map[light.id].insert(light.connections.begin(), light.connections.end());
		for (int id : light.connections) {
			lights.map[id].insert(light.id);
		}
	}
	return lights;
}

void find_order(Lights &lights, int cornerLight, int pickNext, int squareLength) {

	int nextPickNext;
	int nextCornerLight;
	int lightsInLayer;
	int layers = (squareLength / 2) + 1;

	for (int i=0; i<layers; i++) {
		lightsInLayer = (squareLength * 4 - 4);
		lightsInLayer = (lightsInLayer == 0) ? 1 : lightsInLayer;
		vector<int> seen;

		//cout << "LightsInLayer: " << lightsInLayer << endl;

		lights.order.push_back(cornerLight);
		seen.push_back(cornerLight);

		// if (lights.map.size() == 1) {
		if (lightsInLayer == 1) {
			//cout << "map size: " << lights.map.size() << endl;
			cout << "middle: " << cornerLight << endl;		
			//cout << "LightsInLayer SHOULD be 1: " << lightsInLayer << endl;
			//cout << "total visited: " << lights.order.size() << endl;
		} else {

			int tempCorner;
			for (int j=0; j<lightsInLayer-1; j++) {
				lights.order.push_back(pickNext);
				seen.push_back(pickNext);
				for (int connection : lights.map.at(pickNext)) {
					if (connection == cornerLight) {
						continue;
					}
					if (j == 0 && lights.map.at(connection).size() == INTERNAL) {
						nextCornerLight = connection;
					}
					if (j == 1 && lights.map.at(connection).size() == INTERNAL && lightsInLayer == 8) {
						nextPickNext = cornerLight;
					} else if (j == 1 && lights.map.at(connection).size() == INTERNAL) {
						nextPickNext = connection;
					}
					if ((lights.map.at(connection).size() == EDGE || lights.map.at(connection).size() == CORNER)) {
						tempCorner = pickNext;
						pickNext = connection;
					}
				}
				cornerLight = tempCorner;
			}


			//cout << "seen size: " << seen.size() << endl;
			//cout << "map size: " << lights.map.size() << endl;
			for (size_t j=0; j<seen.size(); j++) {
				int id = seen.at(j);
				for (int light : lights.map.at(id)) {
					lights.map.at(light).erase(id);
				}
				lights.map.erase(id);
			}
			//cout << "updated map size: " << lights.map.size() << endl;
			cornerLight = nextCornerLight;
			pickNext = nextPickNext;
			seen = {};
		}
		squareLength = squareLength - 2;
	}
}

void assign_coords(Lights &lights, int squareLength) {
	pair <int, int> shift;
	int maxWidth = 41;
	int minWidth = 0;
	int ring = 0;
	pair <int, int> direction = {1, 0};
	pair <int, int> position = {0, 0};
	for (size_t i=0; i<lights.order.size(); i++) {
		int id = lights.order.at(i);
		if (i == 0) {
			position = {0, 0};
		} else if (i == lights.order.size()-1) {
			position = {-1, -1}; // idc
		} else {
			if (position.first + direction.first == ring && position.second + direction.second == ring) {
				ring += 1;
				maxWidth -= 1;
				minWidth += 1;
				position = {ring, ring};
				direction = {1, 0};
			} else if (position.first + direction.first == maxWidth) {
				direction = {0,1};
				position.second += direction.second;
			} else if (position.first + direction.first < minWidth) {
				direction = {0,-1};
				position.second += direction.second;
			} else if (position.second + direction.second == maxWidth) {
				direction = {-1, 0};
				position.first += direction.first;
			} else if (position.second + direction.second < minWidth) {
				cout << "don't reach me oh no" << endl;
			}
			else {
				position.first += direction.first;
				position.second += direction.second;
			}
		}
		// cout << position.first << " " << position.second << endl;
		lights.coords[id] = {position.first, position.second};
		if (id == 1) {
			int shiftX = 47-position.first;
			int shiftY = 30-position.second;
			shift = {shiftX, shiftY};
		}
	}

	cout << lights.coords.at(1).first + shift.first << ", " << lights.coords.at(1).second + shift.second << endl;
	cout << lights.coords.at(2).first + shift.first << ", " << lights.coords.at(2).second + shift.second << endl;
	cout << lights.coords.at(3).first + shift.first << ", " << lights.coords.at(3).second + shift.second<< endl;
	cout << lights.coords.at(2026).first + shift.first << ", " << lights.coords.at(2026).second + shift.second << endl;
	//cout << "The light with ID 1 goes at coordinates 47,30." << endl;
	// cout << "The light with ID 2 goes at coordinates 29,59." << endl;
	// cout << "The light with ID 3 goes at coordinates 56,35." << endl;

}