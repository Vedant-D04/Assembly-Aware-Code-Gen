#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long H, W, N;
    scanf("%lld %lld %lld", &H, &W, &N);

    vector<pair<long long, long long>> black_cells(N);
    for(long long i = 0; i < N; ++i){
        scanf("%lld %lld", &black_cells[i].first, &black_cells[i].second);
    }

    // Sort black cells to facilitate counting
    sort(black_cells.begin(), black_cells.end());

    // Initialize counts for each possible number of black cells in a 3x3 subrectangle
    vector<long long> counts(10, 0);

    // Iterate over all possible top-left corners of 3x3 subrectangles
    for(long long r = 1; r <= H - 2; ++r){
        for(long long c = 1; c <= W - 2; ++c){
            long long count = 0;
            for(auto& cell : black_cells){
                if(cell.first >= r && cell.first <= r + 2 && cell.second >= c && cell.second <= c + 2){
                    ++count;
                }
            }
            ++counts[count];
        }
    }

    // Output the results
    for(long long i = 0; i <= 9; ++i){
        printf("%lld\n", counts[i]);
    }

    return 0;
}
