#include <iostream>
#include <fstream>
#include <map>
#include <utility>

using namespace std;

int main(int argc, char* argv[]) {

	string inputFile = argv[1];
	ifstream inFile(inputFile);
	pair<int,int> top3[3] = {
		{0,0},
	       	{0,0},
	       	{0,0}
	};
	int a;
	map<int, int> score;
	inFile >> a;

	while(inFile >> a) {
		if (!score.count(a)) {
			score[a] = 0;
		} else {
			score[a]++;
		}
	}

	inFile.close();
	
	for(auto s : score) {
		if (s.second > top3[0].second) {
			top3[2] = top3[1];
			top3[1] = top3[0];
			top3[0] = s;
		}
		else if (s.second > top3[1].second) {
			top3[2] = top3[1];
			top3[1] = s;
		}
		else if (s.second > top3[2].second) {
			top3[2] = s;
		}
	}

	cout << top3[0].first * top3[1].first * top3[2].first;

	return 0;
	
}

