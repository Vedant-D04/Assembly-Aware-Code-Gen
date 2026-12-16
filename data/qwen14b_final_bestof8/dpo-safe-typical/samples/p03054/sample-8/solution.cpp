#include <iostream>
#include <string>
#include <immintrin.h>

using namespace std;

int main(){
    int H, W, N;
    cin >> H >> W >> N;
    int sx, sy;
    cin >> sx >> sy;
    string S, T;
    cin >> S >> T;

    int l = 0, r = W + 1, u = 0, d = H + 1;

    for(int i = N - 1; i >= 0; --i){
        char t = T[i], s = S[i];
        int tl = (t == 'L'), tr = (t == 'R'), tu = (t == 'U'), td = (t == 'D');
        int sl = (s == 'L'), sr = (s == 'R'), su = (s == 'U'), sd = (s == 'D');

        l += sl - tl;
        r -= sr - tr;
        u += su - tu;
        d -= sd - td;

        l = max(0, l);
        r = min(W, r);
        u = max(0, u);
        d = min(H, d);
    }

    if(l < sy && sy < r && u < sx && sx < d) cout << "YES" << '\n';
    else cout << "NO" << '\n';

    return 0;
}
