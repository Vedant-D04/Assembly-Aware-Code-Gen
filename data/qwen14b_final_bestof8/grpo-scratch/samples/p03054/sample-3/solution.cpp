#include <iostream>
#include <string>
using namespace std;

int main() {
    int H, W, N;
    cin >> H >> W >> N;
    int s_r, s_c;
    cin >> s_r >> s_c;
    string S, T;
    cin >> S >> T;

    // Define the movement functions
    auto move = [](int r, int c, char dir) {
        switch(dir) {
            case 'L': return make_pair(r, c - 1);
            case 'R': return make_pair(r, c + 1);
            case 'U': return make_pair(r - 1, c);
            case 'D': return make_pair(r + 1, c);
            default: return make_pair(r, c);
        }
    };

    // Check if the piece can be removed
    bool canRemove = false;
    for(int i = 0; i < N; ++i) {
        // Takahashi's turn
        auto [new_r, new_c] = move(s_r, s_c, S[i]);
        if(new_r <= 0 || new_r > H || new_c <= 0 || new_c > W) {
            canRemove = true;
            break;
        }
        s_r = new_r;
        s_c = new_c;

        // Aoki's turn
        auto [new_r_aoki, new_c_aoki] = move(s_r, s_c, T[i]);
        if(new_r_aoki <= 0 || new_r_aoki > H || new_c_aoki <= 0 || new_c_aoki > W) {
            canRemove = true;
            break;
        }
        s_r = new_r_aoki;
        s_c = new_c_aoki;
    }

    if(canRemove) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }

    return 0;
}
