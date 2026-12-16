#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, X;
    cin >> N >> X;

    vector<int> m(N);
    for(int &v : m) cin >> v;

    // Sort in descending order
    sort(m.begin(), m.end(), greater<int>());

    // First, make one of each type
    int total_moto_used = 0;
    for(int i = 0; i < N; ++i){
        total_moto_used += m[i];
    }

    // Remaining Moto
    int remaining_moto = X - total_moto_used;

    // Now, we can make as many of the smallest doughnut as possible
    int max_doughnuts = N + remaining_moto / m[N-1];

    cout << max_doughnuts << '\n';

    return 0;
}
