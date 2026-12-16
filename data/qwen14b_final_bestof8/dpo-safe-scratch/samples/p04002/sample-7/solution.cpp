#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll H, W, N;
    cin >> H >> W >> N;

    vector<pair<ll, ll>> black_cells(N);
    for(int i = 0; i < N; i++){
        cin >> black_cells[i].first >> black_cells[i].second;
    }

    // Sort black cells for easier processing
    sort(black_cells.begin(), black_cells.end());

    // Initialize an array to count the number of subrectangles with j black cells
    vector<ll> count(10, 0);

    // Iterate over each black cell
    for(const auto& [a, b] : black_cells){
        // Calculate the range of subrectangles that include this black cell
        ll r_start = max(1LL, a - 1);
        ll r_end = min(H - 2, a + 1);
        ll c_start = max(1LL, b - 1);
        ll c_end = min(W - 2, b + 1);

        // Count the number of subrectangles this black cell contributes to
        ll num_subrectangles = (r_end - r_start + 1) * (c_end - c_start + 1);
        
        // Increment the count of subrectangles with exactly 1 black cell
        count[1] += num_subrectangles;
    }

    // Calculate the number of subrectangles with 0 black cells
    ll total_subrectangles = (max(0LL, H-2)) * (max(0LL, W-2));
    count[0] = total_subrectangles;

    // Subtract the count of subrectangles with 1 black cell from those with 0 black cells
    count[0] -= count[1];

    // Output the results
    for(int j = 0; j <= 9; j++){
        cout << count[j] << "\n";
    }

    return 0;
}
