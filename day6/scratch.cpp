#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
	string line = "1-2,3,4";
	line += '\n';
	vector<int> lightsParsed;
	string int_substr = "";
	int substr_toi;
	for (size_t i=0; i<line.size(); i++) {
		char c = line.at(i);
		if (c == '-') {
			cout << "non num detected" << endl;
			substr_toi = stoi(int_substr);
			lightsParsed.push_back(substr_toi);
			int_substr = "";
		}
		else if (c == ',') {
			cout << "non num detected" << endl;
			substr_toi = stoi(int_substr);
			lightsParsed.push_back(substr_toi);
			int_substr = "";
		}
		else if (c == '\n') {
			cout << "end of line detected" << endl;
			substr_toi = stoi(int_substr);
			lightsParsed.push_back(substr_toi);
			int_substr = "";
		} else {
			cout << c << endl;
			int_substr += c;
		}
	}
	cout << "read line: the numbers are:" << endl;
	for (size_t i=0; i<lightsParsed.size(); i++) {
		cout << "#" << i << ": " << lightsParsed.at(i) << endl;
	}
	cout << "=====================================" << endl;
	return 0;
}