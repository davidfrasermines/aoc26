#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>
#include <utility>
#include <optional>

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


void punch_in(int current_value, int &button, optional<long long> &computed_value) {
    switch (button) {
    case 0:
        computed_value = (app(current_value, 3) % 10000 == app(current_value, 3)) ? app(current_value, 3) : current_value;
        break;
    case 1:
        computed_value = (app(current_value, 6) % 10000 == app(current_value, 6)) ? app(current_value, 6) : current_value;
        break;
    case 2:
        computed_value = (mult_a(current_value, 7) % 10000 == mult_a(current_value, 7)) ? mult_a(current_value, 7) : current_value;
        break;
    case 3:
        computed_value = (mult_a(current_value, 9) % 10000 == mult_a(current_value, 9)) ? mult_a(current_value, 9) : current_value;
        break;
    case 4:
        computed_value = (div_a(current_value, 3) % 10000 == div_a(current_value, 3)) ? div_a(current_value, 3) : current_value;
        break;
    case 5:
        computed_value = (a_b(current_value, 0, 9) % 10000 == a_b(current_value, 0, 9)) ? a_b(current_value, 0, 9) : current_value;
        break;
    case 6:
        computed_value = (a_b(current_value, 1, 9) % 10000 == a_b(current_value, 1, 9)) ? a_b(current_value, 1, 9) : current_value;
        break;
    case 7:
        computed_value = (oct(current_value) % 10000 == oct(current_value)) ? oct(current_value) : current_value;
        break;
    case 8:
        computed_value = (bksp(current_value) % 10000 == bksp(current_value)) ? bksp(current_value) : current_value;
        break;
    }
}

void populate_vector(vector<vector<pair<int,optional<long long>>>> &all_values) {
    size_t max = 9999;
    for (size_t i=0; i<=max; i++) {
        vector<pair<int,optional<long long>>> one_value;
        for(int j=0; j<9; j++) {
            pair<int, optional<long long>> button{j, nullopt};
            one_value.push_back(button);
        }
        all_values.push_back(one_value);
    }
}

void print_vector(long long starting_point,vector<vector<pair<int,optional<long long>>>> &all_values) {
    cout << "starting point is: " << starting_point << endl;
    for (size_t i = 0; i<all_values.size(); i++) {
        cout << i << ", ";
        vector<pair<int, optional<long long>>> &vec = all_values.at(i);
        for (size_t j=0; j<vec.size(); j++) {
            int ff = vec.at(j).first; 
            optional<long long> ss = vec.at(j).second; 
            cout << "(" << ff << ", "; 
            if (ss) {
                cout << "" << *ss << "), ";
            } else {
                cout << " null), ";
            }
        }
        cout << endl;
    }
}

void traverse_vector(long long starting_point,vector<vector<pair<int,optional<long long>>>> &all_values, unordered_set<long long> &seen_values) {
    if (seen_values.find(starting_point) != seen_values.end()) {
        return;
    }
    seen_values.insert(starting_point);
    vector<pair<int, optional<long long>>> &vec = all_values.at(starting_point);
    for (size_t i=0; i<vec.size(); i++) {
        int &button_id = vec.at(i).first; 
        optional<long long> &computed_value = vec.at(i).second; 
        punch_in(starting_point, button_id, computed_value);
        traverse_vector(*computed_value, all_values, seen_values);
    }
}


int main() {
    vector<vector<pair<int,optional<long long>>>> all_values;
    unordered_set<long long> seen_values;
    populate_vector(all_values);
    traverse_vector(0, all_values, seen_values);
    print_vector(0, all_values);
    cout << "size: " << seen_values.size() << endl;
    long long total1 = 0;
    long long total2 = 0;
    for (auto value : seen_values) {
        total1 += value;
    }
    for (long long i=0; i<=9999; i++) {
        total2 += i;
    }
    cout << "total 1: " << total1 << ", total 2: " << total2 << endl;
    return 0;
}
