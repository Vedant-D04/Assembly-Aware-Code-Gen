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
    for(int i = 0; i < q; i++) {
        freq[ops[i]]++;
    }
    
    for(int i = 0; i < m; i++) {
        if(freq[i] % n != 0) {
            cout << "No" << '\n';
            return 0;
        }
    }
    
    cout << "Yes" << '\n';
    return 0;
}
