#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    int n, m, q;
    cin >> n >> m >> q;
    vector<int> ops(q);
    for(int i = 0; i < q; i++) {
        cin >> ops[i];
        ops[i]--;
    }

    unordered_map<int, int> freq;
    for(int i = 0; i < q; i++) {
        freq[ops[i]]++;
    }

    bool possible = true;
    for(const auto& [num, count] : freq) {
        if(count % n != 0) {
            possible = false;
            break;
        }
    }

    if(possible) {
        cout << "Yes" << '\n';
    } else {
        cout << "No" << '\n';
    }

    return 0;
}
