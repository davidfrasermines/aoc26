#pragma once
#include <vector>
#include <iostream>
#include <utility>
#include <fstream>
#include <optional>

// read_lights(&vector<)
const int EDGE = 2;
const int CORNER = 3;
const int ORIGIN = 4;

using namespace std;

void read_inputfile(string filename);