#include <iostream>
#include "functions.h"

using namespace std;

/**
 * 
3: 8 1 
2: 9 5 
4: 9 1 
7: 5 8 
size: 9
side: 3
layers = 2
The light with ID 1 goes at coordinates 11,20.
The light with ID 2 goes at coordinates 10,22.
The light with ID 3 goes at coordinates 12,20.
7 -> 12,22

491: 1269 1183 
300: 797 1279 
1216: 282 121 
154: 1159 787 
size: 1681
side: 41
layers: 21
The light with ID 1 goes at coordinates 47,30.
The light with ID 2 goes at coordinates 29,59.
The light with ID 3 goes at coordinates 56,35.
 */

// const int CORNER_LIGHT = 3;
// const int PICK_NEXT = 8;
// const int SQUARE_LENGTH = 3;

// const pair<int, int> P1 = {11, 20}; 
// const pair<int, int> P2 = {10, 22}; 
// const pair<int, int> P3 = {12, 20}; 
// const pair<int, int> PE = {12, 22}; 

const int CORNER_LIGHT = 154;
const int PICK_NEXT = 787;
const int SQUARE_LENGTH = 41;

const pair<int, int> P1 = {11, 20}; 
const pair<int, int> P2 = {10, 22}; 
const pair<int, int> P3 = {12, 20}; 
const pair<int, int> PE = {12, 22};


int main() {
	ifstream inFile("input.txt");
	string line;
	vector<string> lines;
	Lights lights; 
	vector<Corner> corners;


	while(getline(inFile, line)) {
		line += '\n';
		lines.push_back(line);
	}
	lights = parse_lines_into_map(lines);
	find_order(lights, CORNER_LIGHT, PICK_NEXT, SQUARE_LENGTH);
	assign_coords(lights, SQUARE_LENGTH);

	return 0;
}