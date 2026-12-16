#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

int main() {
    string s, t;
    cin >> s >> t;

    int n = s.size(), m = t.size();
    unordered_map<char, int> last_occurrence;

    // Populate the last occurrence map
    for (int i = 0; i < n; ++i) {
        last_occurrence[s[i]] = i;
    }

    int count = 0;

    for (char ch : t) {
        auto it = last_occurrence.find(ch);
        if (it == last_occurrence.end() || it->second >= count) {
            cout << "-1";
            return 0;
        }
        count = it->second + 1;
    }

    cout << count;
    return 0;
}
