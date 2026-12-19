#pragma once
#include <iostream>
#include "types.h"
#include <fstream>

using namespace std;

// helpers
Coord string_to_coord(string strCoord);

void file_to_locations(Locations &locations, string fname);

Coord coords_middle(Coord betweenC1, Coord betweenC2);

Coord coords_add(Coord fromCoord, Coord fromDistance);

Coord find_shovel(Locations &locations, string id);