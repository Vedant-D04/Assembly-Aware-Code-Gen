#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Function to split a string into items (letters and numbers)
vector<string> splitItems(const string& s) {
    vector<string> items;
    string current;
    for (char c : s) {
        if (isdigit(c)) {
            if (!current.empty() && !isdigit(current[0])) {
                items.push_back(current);
                current.clear();
            }
            current += c;
        } else {
            if (!current.empty() && isdigit(current[0])) {
                items.push_back(current);
                current.clear();
            }
            current += c;
        }
    }
    if (!current.empty()) {
        items.push_back(current);
    }
    return items;
}

// Custom comparator function for comparing two strings based on the problem's rules
bool customCompare(const string& a, const string& b) {
    vector<string> itemsA = splitItems(a);
    vector<string> itemsB = splitItems(b);
    
    int i = 0;
    while (i < itemsA.size() && i < itemsB.size()) {
        bool isNumA = isdigit(itemsA[i][0]);
        bool isNumB = isdigit(itemsB[i][0]);
        
        if (isNumA && !isNumB) return true;
        if (!isNumA && isNumB) return false;
        
        if (isNumA) {
            int numA = stoi(itemsA[i]);
            int numB = stoi(itemsB[i]);
            if (numA != numB) return numA < numB;
        } else {
            if (itemsA[i] != itemsB[i]) return itemsA[i] < itemsB[i];
        }
        ++i;
    }
    return itemsA.size() < itemsB.size();
}

int main() {
    int n;
    cin >> n;
    string s0;
    cin >> s0;
    vector<string> ss(n);
    for (int i = 0; i < n; ++i) {
        cin >> ss[i];
    }
    
    // Sort the file names based on the custom comparator
    sort(begin(ss), end(ss), [&](const string& a, const string& b) {
        return customCompare(a, s0) || (a == s0 && b == s0);
    });
    
    // Output the results
    for (const string& s : ss) {
        if (customCompare(s, s0)) {
            cout << "-";
        } else {
            cout << "+";
        }
        cout << endl;
    }
    
    return 0;
}
