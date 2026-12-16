#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m, q;
    cin >> n >> m >> q;
    int aa[q];
    for(int i = 0; i < q; i++) {
        cin >> aa[i];
        aa[i]--;
    }

    int freq[m] = {0};
    int last_pos[m] = {0};

    for(int i = q - 1; i >= 0; i--) {
        int a = aa[i];
        freq[a]++;
        last_pos[a] = i;
    }

    vector<int> positions[n];
    for(int i = 0; i < m; i++) {
        if(freq[i] > 0) {
            positions[freq[i] - 1].push_back(i);
        }
    }

    bool possible = true;
    for(int i = 0; i < n; i++) {
        if(positions[i].size() != m) {
            possible = false;
            break;
        }
    }

    if(possible) {
        cout << "Yes" << '\n';
    } else {
        cout << "No" << '\n';
    }
}
