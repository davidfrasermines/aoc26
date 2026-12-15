#include <iostream>
#include "functions.h"

using namespace std;

int solve_part_one() {
	vector<string> lines;
	ifstream inFile("input.txt");
	string line;
	while(getline(inFile, line)) {
		line += '\n';
		lines.push_back(line);
	}
	
	// come back to shortly: 
	unordered_map<int, unordered_set<int>> lightsGrid = prase_lines_into_map(lines);
	int startingPoint = find_starting_point(lightsGrid);
	int nextStartingPoint = next_starting_point(lightsGrid, startingPoint);
	
	// we want to remove outer perimiter untill find_next_starting_point returns -1
	while(nextStartingPoint != -1) {
		unordered_set<int> perimeter = get_outer_perimiter(lightsGrid, startingPoint).first;
		remove_outer_perimeter(lightsGrid, perimeter);
		startingPoint = find_starting_point(lightsGrid);
		nextStartingPoint = next_starting_point(lightsGrid, startingPoint);
	}
	return startingPoint;
}

string solve_part_two() {
	return "{6, 7}";
}

int main() {
	cout << "Middle of grid is: " << solve_part_one() << endl;
	cout << "The Coords are: " << solve_part_two() << endl;
	return 0;
}
