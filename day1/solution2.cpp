#include <iostream>
#include <fstream>
#include <map>

using namespace std;

int main(int argc, char* argv[]) {

	string inputFile = argv[1];
	ifstream inFile(inputFile);

	int a;
	int total = 1;
	bool found;

	map<int, int> score;

	inFile >> a;

	while(inFile >> a) {
		if (!score.count(a)) {
			score[a] = 1;
		} else {
			score[a]++;
		}
	}

	inFile.close();
	
	for(auto s : score) {
		if (s.second == 1 || s.second == 2) {
			total *= s.first;
		}
	}	

	cout << total << endl;

	return 0;
}

