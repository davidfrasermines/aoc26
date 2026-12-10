#include <iostream>
#include <vector>

using namespace std;

int main() {
    int total = 0;
    vector<int> my_vec;

    for (int i = 0; i<5; i++) {
        total += i;
        my_vec.push_back(i);
    }
    cout << total << endl;
    return 0;
}
