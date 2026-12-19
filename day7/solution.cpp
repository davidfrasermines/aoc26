#include "functions.h"

int main() {
    Locations locations;
    file_to_locations(locations, "input.txt");
    cout << "size of locations: " << locations.map.size() << endl;
    Coord shovelCoord;
    shovelCoord = find_shovel(locations, "SHOVEL");
    cout << "Shovel is at " << shovelCoord.x << "," << shovelCoord.y << endl;
    return 0;
}
