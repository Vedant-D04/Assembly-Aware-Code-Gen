#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> medals(n);
    for (int i = 0; i < n; ++i) {
        cin >> medals[i];
    }

    unordered_set<int> used_depths;
    vector<bool> placed(n, false);

    for (int i = 0; i < n; ++i) {
        int depth = medals[i];
        if (used_depths.find(depth) == used_depths.end()) {
            placed[i] = true;
            used_depths.insert(depth);
        } else {
            // Try to replace a medal with a greater depth
            bool replaced = false;
            for (int j = i - 1; j >= 0; --j) {
                if (medals[j] > depth && placed[j]) {
                    placed[j] = false;
                    used_depths.erase(medals[j]);
                    placed[i] = true;
                    used_depths.insert(depth);
                    replaced = true;
                    break;
                }
            }
            if (!replaced) {
                placed[i] = false;
            }
        }
    }

    for (bool p : placed) {
        if (p) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }

    return 0;
}
