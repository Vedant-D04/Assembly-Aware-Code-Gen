#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

bool compare(const string& a, const string& b) {
    int i = 0;
    while (i < a.size() && i < b.size()) {
        if (a[i] != '?' && b[i] != '?') {
            if (a[i] != b[i]) return a[i] < b[i];
        } else if (a[i] == '?') {
            return true;
        }
        ++i;
    }
    return a.size() < b.size();
}

int main() {
    int N;
    cin >> N;
    vector<string> handles(N);
    for (int i = 0; i < N; ++i) {
        cin >> handles[i];
    }
    string T;
    cin >> T;

    vector<int> positions;
    for (int i = 0; i <= N; ++i) {
        vector<string> currentHandles = handles;
        currentHandles.insert(currentHandles.begin() + i, T);
        sort(currentHandles.begin(), currentHandles.end(), compare);
        if (currentHandles[i] == T) {
            positions.push_back(i + 1);
        }
    }

    for (size_t i = 0; i < positions.size(); ++i) {
        cout << positions[i];
        if (i < positions.size() - 1) {
            cout << " ";
        }
    }
    cout << endl;

    return 0;
}
