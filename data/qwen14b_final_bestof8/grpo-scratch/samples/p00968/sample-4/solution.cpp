#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

enum ItemType {
    LETTER,
    NUMBER
};

struct Item {
    ItemType type;
    string value;

    bool operator<(const Item& other) const {
        if (type != other.type) {
            return type < other.type;
        }
        if (type == LETTER) {
            return value < other.value;
        }
        // Convert to numbers for comparison
        int num1 = stoi(value);
        int num2 = stoi(other.value);
        return num1 < num2;
    }
};

vector<Item> parseFileName(const string& fileName) {
    vector<Item> items;
    for (size_t i = 0; i < fileName.size(); ++i) {
        if (isdigit(fileName[i])) {
            size_t j = i;
            while (j < fileName.size() && isdigit(fileName[j])) {
                ++j;
            }
            items.push_back({NUMBER, fileName.substr(i, j - i)});
            i = j - 1;
        } else {
            items.push_back({LETTER, string(1, fileName[i])});
        }
    }
    return items;
}

int main() {
    int n;
    cin >> n;
    cin.ignore(); // Ignore the newline after the integer

    string s0;
    getline(cin, s0);

    vector<string> fileNames(n);
    for (int i = 0; i < n; ++i) {
        getline(cin, fileNames[i]);
    }

    vector<Item> s0Items = parseFileName(s0);

    for (const auto& fileName : fileNames) {
        vector<Item> fileItems = parseFileName(fileName);
        if (fileItems < s0Items) {
            cout << "-";
        } else {
            cout << "+";
        }
        cout << endl;
    }

    return 0;
}
