#include <gtest/gtest.h>
#include "functions.h"

// String Parsing
TEST(ParsingSingleLine, TwoDigitCammaSeperated) {
	// Simple
	string test_line = "1,2,3";
	test_line += '\n';
	vector<int> extracted_ints = extractIntegersFromLine(test_line);
	int num_ints = extracted_ints.size();
	EXPECT_EQ(num_ints, 3);
	EXPECT_EQ(extracted_ints.at(0), 1);
	EXPECT_EQ(extracted_ints.at(1), 2);
	EXPECT_EQ(extracted_ints.at(2), 3);
}

TEST(ParsingSingleLine, ThreeDigitCammaDashSeperated) {
	// From example
	string test_line = "55-7,666,2";
	test_line += '\n';
	vector<int> extracted_ints = extractIntegersFromLine(test_line);
	int num_ints = extracted_ints.size();
	EXPECT_EQ(num_ints, 4);
	EXPECT_EQ(extracted_ints.at(0), 55);
	EXPECT_EQ(extracted_ints.at(1), 7);
	EXPECT_EQ(extracted_ints.at(2), 666);
	EXPECT_EQ(extracted_ints.at(3), 2);
}

TEST(ParsingManyLines, createMapFromLines) { //badNameButIDEK
	// unordered_map<int, vector<int>> parse_ints_from_file(string filename)
	string line1 = "1,2,3";
	line1 += '\n';
	string line2 = "55-7,666,2";
	line2 += '\n';
	vector<string> lines;
	lines.push_back(line1);
	lines.push_back(line2);
	unordered_map<int, vector<int>> mapFromLines = prase_lines_into_map(lines);
	unordered_map<int, vector<int>> mapFromLinesExpected = {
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


