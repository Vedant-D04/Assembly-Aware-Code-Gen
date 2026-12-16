#include <bits/stdc++.h>
using namespace std;

// Function to normalize the dice faces
vector<int> normalize(vector<int> faces) {
    int min_face = *min_element(faces.begin(), faces.end());
    for (int &face : faces) {
        face -= min_face;
    }
    sort(faces.begin(), faces.end());
    return faces;
}

int main() {
    int n;
    cin >> n;
    vector<vector<int>> dices(n, vector<int>(6));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 6; ++j) {
            cin >> dices[i][j];
        }
    }

    set<vector<int>> unique_dices;
    bool all_different = true;

    for (const auto &dice : dices) {
        vector<int> normalized_dice = normalize(dice);
        if (!unique_dices.insert(normalized_dice).second) {
            all_different = false;
            break;
        }
    }

    cout << (all_different ? "Yes" : "No") << endl;

    return 0;
}
