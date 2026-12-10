#include <iostream>
#include <string>
#include <set>
#include <vector>

using namespace std;

long long app(long long decimal, int a) {
    if (decimal == 0 && a == 0) {
        return decimal;
    }
    string str_decimal = to_string(decimal);
    str_decimal += to_string(a).at(0);
    return stoll(str_decimal);
}

long long mult_a(long long decimal, int a) {
    return decimal * a;
}

long long div_a(long long decimal, int a) {
    return decimal / a;
}

long long a_b(long long decimal, int a, int b) {
    string str_decimal = to_string(decimal);
    char char_a = to_string(a).at(0);
    char char_b = to_string(b).at(0);
    for (size_t i=0; i<str_decimal.size(); i++) {
        if (str_decimal.at(i) == char_a) {
            str_decimal.at(i) = char_b;
        }
    }
    return stoll(str_decimal);
}

long long oct(long long decimal) {
    long long quotient = decimal;
    long long remainder;
    string octal = "";
    int itteration = 1;
    while (quotient != 0) {
        remainder = quotient % 8;
        quotient /= 8;
        octal = to_string(remainder) + octal;
	itteration++;
    }
    if (octal == "") {
      octal = "0";
    }
    return stoll(octal);
}

long long bksp(long long decimal) {
    string str = to_string(decimal);
    str.erase(str.size() - 1);
    if (str == "") { str = "0"; }
    return stoll(str);
}

set<long long> seen_values;

long long punch_in(vector<int> buttons_pressed) {
    long long total = 0;
    for (size_t i=0; i<buttons_pressed.size(); i++) {
        int button = buttons_pressed.at(i);
	switch (button) {
	    case 0: total = app(total, 3); break;
	    case 1: total = app(total, 6); break;
	    case 2: total = mult_a(total, 7); break;
	    case 3: total = mult_a(total, 9); break;
	    case 4: total = div_a(total, 3); break;
	    case 5: total = a_b(total, 0, 9); break;
	    case 6: total = a_b(total, 1, 9); break;
	    case 7: total = oct(total); break;
	    case 8: total = bksp(total); break;
	}
        seen_values.insert(total);
    }
    return total;
}

long long brute(vector<int> buttons_pressed, int loop_level) {
    // base case
    if (loop_level == 4) {
      for(size_t i=0; i<buttons_pressed.size(); i++) {
	cout << buttons_pressed.at(i) << ", ";
      }
      cout << punch_in(buttons_pressed) << endl;
        return 0;
    }
    for (int i=0; i<9; i++) {
        vector<int> copy = buttons_pressed;
        copy.push_back(i);
        brute(copy, loop_level + 1);
    }
    return 0;
}

int main() {
    vector<int> v = {};
    long long hi = brute(v,1); 
    long long tottz = 0;
    for (auto num : seen_values) {
      cout << "VAL: " << num << endl;
      tottz += num;
    }
}
