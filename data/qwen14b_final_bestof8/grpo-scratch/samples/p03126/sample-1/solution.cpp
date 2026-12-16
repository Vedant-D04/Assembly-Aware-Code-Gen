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
        preferences[i].resize(K);
        for (int j = 0; j < K; ++j) {
            cin >> preferences[i][j];
        }
    }

    set<int> common_foods(preferences[0].begin(), preferences[0].end());
    for (int i = 1; i < N; ++i) {
        set<int> current_intersection;
        set_intersection(common_foods.begin(), common_foods.end(),
                         preferences[i].begin(), preferences[i].end(),
                         inserter(current_intersection, current_intersection.begin()));
        common_foods = move(current_intersection);
    }

    cout << common_foods.size() << endl;

    return 0;
}
