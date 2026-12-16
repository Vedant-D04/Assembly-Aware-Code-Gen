#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = s.size();
    vector<int> rock(n + 1), paper(n + 1);

    for (int i = 0; i < n; ++i) {
        rock[i + 1] = rock[i] + (s[i] == 'g');
        paper[i + 1] = paper[i] + (s[i] == 'p');
    }

    int max_score = 0;
    for (int i = 0; i < n; ++i) {
        int wins = rock[n] - rock[i] + (paper[i] - paper[0]);
        int losses = paper[n] - paper[i] + (rock[i] - rock[0]);
        max_score = max(max_score, wins - losses);
    }

    cout << max_score << "\n";

    return 0;
}
