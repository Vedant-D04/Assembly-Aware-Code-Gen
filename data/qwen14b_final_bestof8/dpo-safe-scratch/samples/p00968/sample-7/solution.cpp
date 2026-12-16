#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Item {
    bool isNumber;
    string value;

    Item(bool num, const string& val) : isNumber(num), value(val) {}

    bool operator<(const Item& other) const {
        if (isNumber != other.isNumber) {
            return isNumber < other.isNumber; // Numbers come before letters
        }
        if (isNumber) {
            return stoi(value) < stoi(other.value); // Compare numeric values
        }
        return value < other.value; // Compare ASCII values for letters
    }
};

vector<Item> parse(const string& s) {
    vector<Item> result;
    string current;
    for (char c : s) {
        if (isdigit(c)) {
            if (!current.empty() && !isdigit(current[0])) {
                result.emplace_back(false, current);
                current.clear();
            }
            current += c;
        } else {
            if (!current.empty() && isdigit(current[0])) {
                result.emplace_back(true, current);
                current.clear();
            }
            current += c;
        }
    }
    if (!current.empty()) {
        result.emplace_back(isdigit(current[0]), current);
    }
    return result;
}

int main() {
    int n;
    cin >> n;
    cin.ignore(); // Consume newline after integer input

    vector<string> files(n + 1);
    for (int i = 0; i <= n; ++i) {
        getline(cin, files[i]);
    }

    vector<Item> baseItems = parse(files[0]);

    for (int i = 1; i <= n; ++i) {
        vector<Item> currentItems = parse(files[i]);
        if (baseItems == currentItems) {
            cout << "+" << endl;
        } else {
            bool comesBefore = lexicographical_compare(begin(baseItems), end(baseItems),
                                                        begin(currentItems), end(currentItems));
            cout << (comesBefore ? "-" : "+") << endl;
        }
    }

    return 0;
}
