#include <gtest/gtest.h>
#include "functions.h"

TEST(ParsingSingleLine, SingleDigit3vals) {
	string test_line = "1-2,3";
	test_line += '\n';
	pair<int, unordered_set<int>> seen_ints = extractIntegersFromLine(test_line);
	
	EXPECT_EQ(seen_ints.second.size(), 2);
	seen_ints.second.insert(2);
	EXPECT_EQ(seen_ints.second.size(), 2);
	seen_ints.second.insert(3);
	EXPECT_EQ(seen_ints.second.size(), 2);
	seen_ints.second.insert(1);
	EXPECT_EQ(seen_ints.second.size(), 3);	
	EXPECT_EQ(seen_ints.first, 1);
}

TEST(ParsingSingleLine, ThreeDigit4vals) {
	string test_line = "55-7,666,2";
	test_line += '\n';
	pair<int, unordered_set<int>> seen_ints = extractIntegersFromLine(test_line);
	
	EXPECT_EQ(seen_ints.second.size(), 3);
	seen_ints.second.insert(7);
	EXPECT_EQ(seen_ints.second.size(), 3);
	seen_ints.second.insert(666);
	EXPECT_EQ(seen_ints.second.size(), 3);
	seen_ints.second.insert(2);
	EXPECT_EQ(seen_ints.second.size(), 3);
	seen_ints.second.insert(55);
	EXPECT_EQ(seen_ints.second.size(), 4);
	EXPECT_EQ(seen_ints.first, 55);
}

TEST(ParsingManyLines, createMapFromLines) {
	string line1 = "1-2,3";
	line1 += '\n';
	string line2 = "55-7,666,2";
	line2 += '\n';
	vector<string> lines;
	lines.push_back(line1);
	lines.push_back(line2);
	unordered_map<int, unordered_set<int>> mapFromLines = prase_lines_into_map(lines);
	unordered_map<int, unordered_set<int>> mapFromLinesExpected = {
		{1, {2,3}},
		{2, {1,55}},
		{3, {1}},
		{55, {7,666,2}},
		{7, {55}},
		{666, {55}},
	};

	EXPECT_EQ(mapFromLines.at(1), mapFromLinesExpected.at(1));
	EXPECT_EQ(mapFromLines.at(2), mapFromLinesExpected.at(2));
	EXPECT_EQ(mapFromLines.at(3), mapFromLinesExpected.at(3));
	EXPECT_EQ(mapFromLines.at(55), mapFromLinesExpected.at(55));
	EXPECT_EQ(mapFromLines.at(7), mapFromLinesExpected.at(7));
	EXPECT_EQ(mapFromLines.at(666), mapFromLinesExpected.at(666));
}

TEST(ParsingManyLines, createMapFromFile) {
	vector<string> lines;
	ifstream inFile("example.txt");
	string line;
	while(getline(inFile, line)) {
		line += '\n';
		lines.push_back(line);
	}
	unordered_map<int, unordered_set<int>> mapFromLines = prase_lines_into_map(lines);
	unordered_map<int, unordered_set<int>> mapFromLinesExpected = {
		{1, {4, 6, 3}},
		{2, {5, 9}},
		{3, {1, 8}},
		{4, {1, 9}},
		{5, {7, 6, 2}},
		{6, {9, 8, 1, 5}},
		{7, {8, 5}},
		{8, {7, 6, 3}},
		{9, {6, 2, 4}},
	};

	EXPECT_EQ(mapFromLines.at(1), mapFromLinesExpected.at(1));
	EXPECT_EQ(mapFromLines.at(2), mapFromLinesExpected.at(2));
	EXPECT_EQ(mapFromLines.at(3), mapFromLinesExpected.at(3));
	EXPECT_EQ(mapFromLines.at(4), mapFromLinesExpected.at(4));
	EXPECT_EQ(mapFromLines.at(5), mapFromLinesExpected.at(5));
	EXPECT_EQ(mapFromLines.at(6), mapFromLinesExpected.at(6));
	EXPECT_EQ(mapFromLines.at(7), mapFromLinesExpected.at(7));
}

TEST(ReadMap, findStartingPoint) {
	unordered_map<int, unordered_set<int>> lightGrid = {
		{1, {4, 6, 3}},
		{2, {5, 9}},
		{3, {1, 8}},
		{4, {1, 9}},
		{5, {7, 6, 2}},
		{6, {9, 8, 1, 5}},
		{7, {8, 5}},
		{8, {7, 6, 3}},
		{9, {6, 2, 4}},
	};
	int startingID = find_starting_point(lightGrid);
	bool foundAnEdge = startingID == 2 || startingID == 3 || startingID == 4 || startingID == 7; // how awful
	
	EXPECT_EQ(foundAnEdge, true);
	
	lightGrid = {
		{1, {4, 6, 3}},
		{4, {1, 9}},
		{5, {7, 6, 2}},
		{6, {9, 8, 1, 5}},
		{8, {7, 6, 3}},
		{9, {6, 2, 4}},
	};
	startingID = find_starting_point(lightGrid);
	
	EXPECT_EQ(startingID, 4);

	lightGrid = {
		{6, {}},
	};
	startingID = find_starting_point(lightGrid);

	EXPECT_EQ(startingID, 6);
}



TEST(ReadMap, findNextStartingPoint) { // I'm going to pretend this function works for now
	unordered_map<int, unordered_set<int>> lightGrid = {
		{1, {4, 6, 3}},
		{2, {5, 9}},
		{3, {1, 8}},
		{4, {1, 9}},
		{5, {7, 6, 2}},
		{6, {9, 8, 1, 5}},
		{7, {8, 5}},
		{8, {7, 6, 3}},
		{9, {6, 2, 4}},
	};

	int nextStartingID = next_starting_point(lightGrid, 2);
	EXPECT_EQ(nextStartingID, 6);
	nextStartingID = next_starting_point(lightGrid, 3);
	EXPECT_EQ(nextStartingID, 6);
	nextStartingID = next_starting_point(lightGrid, 4);
	EXPECT_EQ(nextStartingID, 6);
	nextStartingID = next_starting_point(lightGrid, 7);
	EXPECT_EQ(nextStartingID, 6);

	lightGrid = {
		{6, {}},
	};
	nextStartingID = next_starting_point(lightGrid, 6);
	EXPECT_EQ(nextStartingID, -1);

}

TEST(ReadMap, getPerimeter) {
	unordered_map<int, unordered_set<int>> lightsGrid = {
		{1, {4, 6, 3}},
		{2, {5, 9}},
		{3, {1, 8}},
		{4, {1, 9}},
		{5, {7, 6, 2}},
		{6, {9, 8, 1, 5}},
		{7, {8, 5}},
		{8, {7, 6, 3}},
		{9, {6, 2, 4}},
	};
	unordered_set<int> perimeter = get_outer_perimiter(lightsGrid, 2).first;
	unordered_set<int> expectedPerimeter = {1,2,3,4,5,7,8,9};

	EXPECT_EQ(perimeter, expectedPerimeter);
	
	lightsGrid = {
		{1, {6 ,2 }},
		{2, {7 ,1 ,3 }},
		{3, {8 ,2 ,4 }},
		{4, {9 ,3 ,5 }},
		{5, {10 ,4 }},
		{6, {1 ,11 ,7 }},
		{7, {2 ,12 ,6 ,8 }},
		{8, {3 ,13 ,7 ,9 }},
		{9, {4 ,14 ,8 ,10 }},
		{10, {5 ,15 ,9 }},
		{11, {6 ,16 ,12 }},
		{12, {7 ,17 ,11 ,13 }},
		{13, {8 ,18 ,12 ,14 }},
		{14, {9 ,19 ,13 ,15 }},
		{15, {10 ,20 ,14 }},
		{16, {11 ,21 ,17 }},
		{17, {12 ,22 ,16 ,18 }},
		{18, {13 ,23 ,17 ,19 }},
		{19, {14 ,24 ,18 ,20 }},
		{20, {15 ,25 ,19 }},
		{21, {16 ,22 }},
		{22, {17 ,21 ,23 }},
		{23, {18 ,22 ,24 }},
		{24, {19 ,23 ,25 }},
		{25, {20 ,24 }},
	};
	expectedPerimeter = {1,2,3,4,5,6,10,11,15,16,20,21,22,23,24,25};
	perimeter = get_outer_perimiter(lightsGrid, 1).first;

	EXPECT_EQ(perimeter, expectedPerimeter);
}

TEST(ModifyMap, removePerimiter) {
	unordered_map<int, unordered_set<int>> lightsGrid = {
		{1, {4, 6, 3}},
		{2, {5, 9}},
		{3, {1, 8}},
		{4, {1, 9}},
		{5, {7, 6, 2}},
		{6, {9, 8, 1, 5}},
		{7, {8, 5}},
		{8, {7, 6, 3}},
		{9, {6, 2, 4}},
	};
	unordered_set<int> perimeter = {1,2,3,4,5,7,8,9};
	unordered_map<int, unordered_set<int>> expectedLightsGrid = {
		{6, {}},
	};

	remove_outer_perimeter(lightsGrid, perimeter);
	EXPECT_EQ(lightsGrid, expectedLightsGrid);
	
		lightsGrid = {
		{1, {6 ,2 }},
		{2, {7 ,1 ,3 }},
		{3, {8 ,2 ,4 }},
		{4, {9 ,3 ,5 }},
		{5, {10 ,4 }},
		{6, {1 ,11 ,7 }},
		{7, {2 ,12 ,6 ,8 }},
		{8, {3 ,13 ,7 ,9 }},
		{9, {4 ,14 ,8 ,10 }},
		{10, {5 ,15 ,9 }},
		{11, {6 ,16 ,12 }},
		{12, {7 ,17 ,11 ,13 }},
		{13, {8 ,18 ,12 ,14 }},
		{14, {9 ,19 ,13 ,15 }},
		{15, {10 ,20 ,14 }},
		{16, {11 ,21 ,17 }},
		{17, {12 ,22 ,16 ,18 }},
		{18, {13 ,23 ,17 ,19 }},
		{19, {14 ,24 ,18 ,20 }},
		{20, {15 ,25 ,19 }},
		{21, {16 ,22 }},
		{22, {17 ,21 ,23 }},
		{23, {18 ,22 ,24 }},
		{24, {19 ,23 ,25 }},
		{25, {20 ,24 }},
	};
	expectedLightsGrid = { // 1-6 10,11 15,16 20-25 // something messed up but anyway
		{7, {12 ,8 }}, // c
		{8, {13 ,7 ,9 }},
		{9, {14 ,8}},//c
		{12, {7 ,17,13 }},
		{13, {8 ,18 ,12 ,14 }},
		{14, {9 ,19 ,13 }},
		{17, {12 ,18 }}, //c
		{18, {13 ,17 ,19 }},
		{19, {14,18}}, // c
	};
	perimeter = {1,2,3,4,5,6,10,11,15,16,20,21,22,23,24,25};

	remove_outer_perimeter(lightsGrid, perimeter);
	EXPECT_EQ(lightsGrid, expectedLightsGrid);
	
}

// void assign_coords_along_perimeter(unordered_set<int> perimeter, unordered_map<int, unordered_set<int>> lightsGrid, unordered_map<int, pair<int, int>> &coords)

// welp we end there i guess
TEST(AssignCoords, alongPerimeter) {
	unordered_map<int, unordered_set<int>> lightsGrid = {
		{1, {4, 6, 3}},
		{2, {5, 9}},
		{3, {1, 8}},
		{4, {1, 9}},
		{5, {7, 6, 2}},
		{6, {9, 8, 1, 5}},
		{7, {8, 5}},
		{8, {7, 6, 3}},
		{9, {6, 2, 4}},
	};
	unordered_map<int, pair<int,int>> coords = {};
	unordered_map<int, pair<int,int>> expected_coords;
	vector<int> perimeter = get_outer_perimiter(lightsGrid, 2).second;
	if (perimeter.at(1) == 5) {
		expected_coords = {
			{2, {0,0}},
			{5, {1,0}},
			{7, {2,0}}, 
			{8, {2,1}},
			{3, {2,2}},
			{1, {1,2}},
			{4, {0,2}},
			{9, {0,1}},
		};
	} else {
		expected_coords = {
			{2, {0,0}},
			{9, {1,0}},
			{4, {2,0}}, 
			{1, {2,1}},
			{3, {2,2}},
			{8, {1,2}},
			{7, {0,2}},
			{5, {0,1}},
		};
	}
	assign_coords_along_perimeter(perimeter, lightsGrid, coords);
	EXPECT_EQ(coords.size(), 8);
	EXPECT_EQ(coords, expected_coords);

}

TEST(GraphTransformation, DetermineShift) {
	pair<int, int> point_a = {5, 3};
	pair<int, int> point_b = {1, -1};
	pair<int, int> delta;
	pair<int, int> deltaExpected = {-4, -4};
	delta = getGridShift(point_a,  point_b);
	EXPECT_EQ(delta, deltaExpected);
}

TEST(GraphTransformation, applyConstantShift) {
	pair<int, int> shift = {5, -3};
	unordered_map<int, pair<int, int>> coords = {
		{1, {0, 0}},
		{2, {1, 0}},
		{3, {1, 1}},
		{4, {0, 1}},
	};
	unordered_map<int, pair<int, int>> expectedCoords = {
		{1, {5, -3}},
		{2, {6, -3}},
		{3, {6, -2}},
		{4, {5, -2}},
	};
	applyConstantShift(shift, coords);
	EXPECT_EQ(coords, expectedCoords);
	coords = {
		{1, {0, 0}},
		{2, {1, 0}},
		{3, {2, 0}},
		{4, {0, 1}},
		{5, {1, 1}},
		{6, {2, 1}},
		{7, {0, 2}},
		{8, {1, 2}},
		{9, {2, 2}},
	};
	expectedCoords = {
		{1, {5, -3}},
		{2, {6, -3}},
		{3, {7, -3}},
		{4, {5, -2}},
		{5, {6, -2}},
		{6, {7, -2}},
		{7, {5, -1}},
		{8, {6, -1}},
		{9, {7, -1}},
	};
	applyConstantShift(shift, coords);
	EXPECT_EQ(coords, expectedCoords);
}

TEST(GraphTransformation, determineShouldTransform) { // this test depends on a lot of other functions
						      // but i'm rolling with it for this small project
						      // I think this is bad form though
	vector<string> lines;
	ifstream inFile("example.txt");
	string line;

	while(getline(inFile, line)) {
		line += '\n';
		lines.push_back(line);
	}

	unordered_map<int, unordered_set<int>> lightsGrid = prase_lines_into_map(lines);
	int startingPoint = find_starting_point(lightsGrid);
	int nextStartingPoint = next_starting_point(lightsGrid, startingPoint);
	unordered_map<int, pair<int, int>> coords;

	
	while(nextStartingPoint != -1) {
		vector<int> perimeter = get_outer_perimiter(lightsGrid, startingPoint).second; // ordered perimeter
		unordered_set<int> setPerimeter = get_outer_perimiter(lightsGrid, startingPoint).first; // ordered perimeter
		assign_coords_along_perimeter(perimeter, lightsGrid, coords);
		remove_outer_perimeter(lightsGrid, setPerimeter);
		startingPoint = find_starting_point(lightsGrid);
		nextStartingPoint = next_starting_point(lightsGrid, startingPoint);
	}
	// in theory we have all the LIGHTS mapped to COORDINATES for the EXAMPLE from AOC
	// lets NOW TEST with their GIVEN point 1 point 2 & point 3 a little
	// but first
	// In the above example, if you were to instead place the light with ID 1 at 11,20, place the light with ID 2 at 10,22, and place the light with ID 3 at 12,20,

	pair<int, int> expected_p1 = {11,20};
	pair<int, int> expected_p2 = {10,22};
	pair<int, int> expected_p3 = {12,20};
	pair<int, int> p1 = coords.at(1);
	pair<int, int> p2 = coords.at(2);
	pair<int, int> p3 = coords.at(3);
	pair<int, int> shift;

	shift = getGridShift(p1, expected_p1);
	applyConstantShift(shift, coords);
	for (auto v : coords) {
		cout << "look at this: ----->";
		cout << v.first << ", " << "(" << v.second.first << "), (" << v.second.second << ")" << endl;
	}
	EXPECT_EQ(expected_p1, coords.at(1)); // I acknowledge this should be in the previous test
	
	bool expectedValues = true;
	EXPECT_EQ(abs(expected_p2.first), abs(p2.first));
	EXPECT_EQ(abs(expected_p2.second), abs(p2.second));
	EXPECT_EQ(abs(expected_p3.first), abs(p3.first));
	EXPECT_EQ(abs(expected_p3.second), abs(p3.second)); //  I acknowledge this should be in the previous test

	//pair<bool, bool> shouldTransform;
	//shouldTransform = determineTransform(actualPointB, expectedPointB);
	//EXPECT_EQ(1,1);
}
