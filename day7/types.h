#include <string>
#include <utility>
#include <unordered_map>

const int AT = 1;
const int FROM = 2;
const int BETWEEN = 3;

struct Coord {
    int x;
    int y;
};

struct Location {
    int type;
    Coord at;
    std::string fromLocation;
    Coord fromDistance;
    std::string betweenP1;
    std::string betweenP2;
};

struct Locations {
    std::unordered_map<std::string, Location> map;
};

