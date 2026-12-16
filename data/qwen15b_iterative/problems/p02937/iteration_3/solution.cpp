#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string s, t;
    cin >> s >> t;

    int n = s.size(), m = t.size();
    vector<int> last_occurrence(26, -1);

    // Populate the last occurrence vector
    for (int i = 0; i < n; ++i) {
        last_occurrence[s[i] - 'a'] = i;
    }

    int count = 0;

    for (char ch : t) {
        if (last_occurrence[ch - 'a'] >= count) {
            count = last_occurrence[ch - 'a'] + 1;
        } else {
            cout << "-1";
            return 0;
        }
    }

    cout << count;
    return 0;
}
