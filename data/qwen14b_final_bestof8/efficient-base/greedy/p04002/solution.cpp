#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll H, W, N;
    cin >> H >> W >> N;

    vector<pair<ll, ll>> painted(N);
    for(auto &p : painted){
        cin >> p.first >> p.second;
    }

    // Sort the painted cells by row and then by column
    sort(painted.begin(), painted.end());

    // Count the number of 3x3 subrectangles containing exactly j black cells
    vector<ll> count(10, 0);

    // Iterate over all possible top-left corners of 3x3 subrectangles
    for(ll r = 1; r <= H - 2; ++r){
        for(ll c = 1; c <= W - 2; ++c){
            ll black_count = 0;

            // Check if each cell in the 3x3 subrectangle is painted
            for(ll dr = 0; dr < 3; ++dr){
                for(ll dc = 0; dc < 3; ++dc){
                    ll rr = r + dr;
                    ll cc = c + dc;

                    // Binary search to find if (rr, cc) is in the painted list
                    auto it = lower_bound(painted.begin(), painted.end(), make_pair(rr, cc));
                    if(it != painted.end() && it->first == rr && it->second == cc){
                        ++black_count;
                    }
                }
            }

            // Increment the count for the number of black cells in this subrectangle
            ++count[black_count];
        }
    }

    // Output the results
    for(ll j = 0; j < 10; ++j){
        cout << count[j] << '\n';
    }

    return 0;
}
