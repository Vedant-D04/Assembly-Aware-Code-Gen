#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

int main() {
    string S;
    cin >> S;
    
    unordered_map<char, int> count;
    for (char c : S) {
        count[c]++;
    }
    
    int max_count = 0;
    for (const auto& p : count) {
        if (p.second > max_count) {
            max_count = p.second;
        }
    }
    
    if (max_count <= (S.size() + 1) / 2) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }
    
    return 0;
}
