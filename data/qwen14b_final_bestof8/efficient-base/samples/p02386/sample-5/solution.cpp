#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<set<int>> dices(n);
    for (int i = 0; i < n; ++i) {
        set<int> faces;
        for (int j = 0; j < 6; ++j) {
            int face;
            cin >> face;
            faces.insert(face);
        }
        dices[i] = move(faces);
    }

    sort(dices.begin(), dices.end());

    bool allDifferent = true;
    for (int i = 1; i < n; ++i) {
        if (dices[i] == dices[i - 1]) {
            allDifferent = false;
            break;
        }
    }

    cout << (allDifferent ? "Yes\n" : "No\n");

    return 0;
}
