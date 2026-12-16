#include <iostream>
#include <vector>
#include <set>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<set<int>> preferences(N);
    for (int i = 0; i < N; ++i) {
        int K;
        cin >> K;
        for (int j = 0; j < K; ++j) {
            int food;
            cin >> food;
            preferences[i].insert(food);
        }
    }

    set<int> common(preferences[0].begin(), preferences[0].end());
    for (int i = 1; i < N; ++i) {
        set<int> temp;
        set_intersection(common.begin(), common.end(),
                          preferences[i].begin(), preferences[i].end(),
                          inserter(temp, temp.begin()));
        common = move(temp);
    }

    cout << common.size() << endl;

    return 0;
}
