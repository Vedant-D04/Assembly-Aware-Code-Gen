#include <iostream>
#include <unordered_map>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C, N;
    cin >> R >> C >> N;

    unordered_map<int, long long> diff1, diff2;

    for(int i = 0; i < N; ++i){
        int r, c;
        long long a;
        cin >> r >> c >> a;

        // Adjust 1-based index to 0-based
        --r;
        --c;

        if(r > 0 && c > 0){
            long long expected_diff = a - diff1[r*C + c - C];
            if(diff2[(r-1)*C + c] == 0){
                diff2[(r-1)*C + c] = expected_diff;
            }
            else if(diff2[(r-1)*C + c] != expected_diff){
                cout << "No\n";
                return 0;
            }
        }

        if(c > 0){
            long long expected_diff = a - diff2[r*C + c - 1];
            if(diff1[r*C + c] == 0){
                diff1[r*C + c] = expected_diff;
            }
            else if(diff1[r*C + c] != expected_diff){
                cout << "No\n";
                return 0;
            }
        }
    }

    cout << "Yes\n";
    return 0;
}
