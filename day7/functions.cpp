#include <iostream>
#include "types.h"
#include <fstream>

using namespace std;

// helpers
Coord string_to_coord(string strCoord) 
{
    string x;
    string y;
    Coord c;
    bool readX = true;
    for (size_t i=0; i<strCoord.size(); i++) 
    {
        if (strCoord.at(i) == ',') 
        {
            readX = false;
            continue;
        }
        if (strCoord.at(i) == '+')
            continue;
        if (readX) 
            x += strCoord.at(i);
        else 
            y += strCoord.at(i);
    }
    c.x = stoi(x);
    c.y = stoi(y);
    return c;
}

void file_to_locations(Locations &locations, string fname) 
{
    ifstream inFile(fname);
    string word;
    while (inFile >> word) 
    {
        string id = word;
        string type;
        string junk; // "is" "and" "from"
        string strCoord;
        string betweenP1;
        string betweenP2;
        string fromLocation;
        Coord at;
        Coord fromDistance;
        inFile >> junk; // "is"
        inFile >> type;
        if (type == "at") 
        {
            inFile >> strCoord;
            at = string_to_coord(strCoord);
            Location location;
            location.type = AT;
            location.at = at;
            locations.map[id] = location;
            cout << "id: " << id << " at " << at.x << "," << at.y << endl;
        } 
        else if (type == "between")
        {
            inFile >> betweenP1;
            inFile >> junk; // "and"
            inFile >> betweenP2;
            Location location;
            location.type = BETWEEN;
            location.betweenP1 = betweenP1;
            location.betweenP2 = betweenP2;
            locations.map[id] = location;
            cout << "id: " << id << " between " << betweenP1 << " " << betweenP2 << endl;
        }
        else {
            fromDistance = string_to_coord(type);
            inFile >> junk; // "from"
            inFile >> fromLocation;
            Location location;
            location.type = FROM;
            location.fromLocation = fromLocation;
            location.fromDistance = fromDistance;
            locations.map[id] = location;
            cout << "id: " << id << " " << fromDistance.x << "," << fromDistance.y << " from " << fromLocation << endl;
        }
    }
}

Coord coords_middle(Coord betweenC1, Coord betweenC2)
{
    Coord c;
    c.x = (betweenC1.x + betweenC2.x) / 2;
    c.y = (betweenC1.y + betweenC2.y) / 2;
    return c;
}

Coord coords_add(Coord fromCoord, Coord fromDistance)
{
    Coord c;
    c.x = fromCoord.x + fromDistance.x;
    c.y = fromCoord.y + fromDistance.y;
    return c;
}


Coord find_shovel(Locations &locations, string id)
{
    Location location = locations.map.at(id);
    int type = location.type;
    if (type == AT) 
        return location.at;
    else if (type == BETWEEN)
    {
        Coord betweenC1 = find_shovel(locations, location.betweenP1);
        Coord betweenC2 = find_shovel(locations, location.betweenP2);
        return coords_middle(betweenC1, betweenC2);
    }
    else if (type == FROM)
    {
        Coord fromCoord = find_shovel(locations, location.fromLocation);
        return coords_add(fromCoord, location.fromDistance);
    }
    else 
    {
        cout << "Type not found in find_shovel" << endl;
        Coord c;
        return c;
    }
}

