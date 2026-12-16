#include <iostream>
#include <vector>

using namespace std;

int main() {
    int R, C, N;
    cin >> R >> C >> N;
    
    vector<int> row(R + 1), col(C + 1);
    
    for(int i = 0; i < N; ++i) {
        int r, c, a;
        cin >> r >> c >> a;
        row[r] ^= a;
        col[c] ^= a;
    }
    
    bool possible = true;
    for(int r = 1; r <= R; ++r) {
        for(int c = 1; c <= C; ++c) {
            if((row[r] ^ col[c]) & 1) {
                possible = false;
                break;
            }
        }
        if(!possible) break;
    }
    
    cout << (possible ? "Yes" : "No") << endl;
    
    return 0;
}
