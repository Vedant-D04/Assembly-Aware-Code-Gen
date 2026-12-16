#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m, q;
    cin >> n >> m >> q;
    vector<int> ops(q);
    for(int i = 0; i < q; i++) {
        cin >> ops[i];
        ops[i]--;
    }

    vector<int> freq(m, 0);
    for(int op : ops) {
        freq[op]++;
    }

    bool possible = true;
    for(int count : freq) {
        if(count % n != 0) {
            possible = false;
            break;
        }
    }

    cout << (possible ? "Yes" : "No") << '\n';
    return 0;
}
