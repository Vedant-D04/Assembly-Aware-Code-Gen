#include <iostream>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

bool compare_items(const string& s1, int& pos1, const string& s2, int& pos2) {
    bool is_digit1 = isdigit(s1[pos1]);
    bool is_digit2 = isdigit(s2[pos2]);

    if (is_digit1 && !is_digit2) return true;
    if (!is_digit1 && is_digit2) return false;

    int start1 = pos1, start2 = pos2;
    while (pos1 < s1.size() && isdigit(s1[pos1])) ++pos1;
    while (pos2 < s2.size() && isdigit(s2[pos2])) ++pos2;

    if (is_digit1) {
        int num1 = stoi(s1.substr(start1, pos1 - start1));
        int num2 = stoi(s2.substr(start2, pos2 - start2));
        if (num1 != num2) return num1 < num2;
    } else {
        if (s1.substr(start1, pos1 - start1) != s2.substr(start2, pos2 - start2)) {
            return s1.substr(start1, pos1 - start1) < s2.substr(start2, pos2 - start2);
        }
    }

    return false;
}

bool compare_files(const string& s0, const string& s1) {
    int pos0 = 0, pos1 = 0;
    while (pos0 < s0.size() && pos1 < s1.size()) {
        if (compare_items(s0, pos0, s1, pos1)) return true;
        if (compare_items(s1, pos1, s0, pos0)) return false;
    }
    return pos1 < pos0;
}

int main() {
    int n;
    cin >> n;

    vector<string> files(n + 1);
    for (int i = 0; i <= n; ++i) {
        cin >> files[i];
    }

    string s0 = files[0];
    for (int i = 1; i <= n; ++i) {
        if (compare_files(s0, files[i])) cout << "-";
        else cout << "+";
        cout << endl;
    }

    return 0;
}
