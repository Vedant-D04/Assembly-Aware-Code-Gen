#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    int R, C, N;
    cin >> R >> C >> N;
    
    vector<int> diff1(100001, -1); // diff for even rows, even cols
    vector<int> diff2(100001, -1); // diff for even rows, odd cols
    vector<int> diff3(100001, -1); // diff for odd rows, even cols
    vector<int> diff4(100001, -1); // diff for odd rows, odd cols
    
    for(int i = 0; i < N; ++i) {
        int r, c, a;
        cin >> r >> c >> a;
        --r; --c; // Convert to 0-based index
        
        if(r % 2 == 0 && c % 2 == 0) { // even, even
            if(diff1[c/2] == -1) {
                diff1[c/2] = a;
            } else if(diff1[c/2] != a) {
                cout << "No" << endl;
                return 0;
            }
        } else if(r % 2 == 0 && c % 2 == 1) { // even, odd
            if(diff2[c/2] == -1) {
                diff2[c/2] = a;
            } else if(diff2[c/2] != a) {
                cout << "No" << endl;
                return 0;
            }
        } else if(r % 2 == 1 && c % 2 == 0) { // odd, even
            if(diff3[c/2] == -1) {
                diff3[c/2] = a;
            } else if(diff3[c/2] != a) {
                cout << "No" << endl;
                return 0;
            }
        } else { // odd, odd
            if(diff4[c/2] == -1) {
                diff4[c/2] = a;
            } else if(diff4[c/2] != a) {
                cout << "No" << endl;
                return 0;
            }
        }
    }
    
    cout << "Yes" << endl;
    return 0;
}
