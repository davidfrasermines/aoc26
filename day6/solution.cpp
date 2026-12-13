#include <iostream>
#include "functions.h"

using namespace std;

int main() {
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
	for (auto light : lightGrid) {
		// will throw warning cuz i'm not using light
		cout << "what's going on bro" << endl;
	}
	return 0;
}
