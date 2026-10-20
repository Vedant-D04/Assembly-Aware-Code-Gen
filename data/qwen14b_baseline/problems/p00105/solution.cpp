#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    map<string, vector<int>> index;
    string word;
    int page_number;

    // Read input pairs
    while (cin >> word >> page_number) {
        index[word].push_back(page_number);
    }

    // Print the sorted index
    for (const auto& entry : index) {
        cout << entry.first << endl;
        for (int page : entry.second) {
            cout << page << " ";
        }
        cout << endl;
    }

    return 0;
}
