#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string s, t;
    cin >> s >> t;

    int n = s.size(), m = t.size();
    vector<int> last_occurrence(26, -1);

    // Populate the last occurrence array
    for (int i = 0; i < n; ++i) {
        last_occurrence[s[i] - 'a'] = i;
    }

    int count = 0;

    for (char ch : t) {
        int index = last_occurrence[ch - 'a'];
        if (index == -1 || index >= count) {
            cout << "-1";
            return 0;
        }
        count = index + 1;
    }

    cout << count;
    return 0;
}
