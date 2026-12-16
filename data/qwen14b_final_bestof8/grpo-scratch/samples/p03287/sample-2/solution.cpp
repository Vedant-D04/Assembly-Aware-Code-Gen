#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll M;
    cin >> N >> M;

    vector<ll> A(N);
    for(int i = 0; i < N; ++i){
        cin >> A[i];
    }

    vector<ll> prefix_sum(N + 1, 0);
    for(int i = 0; i < N; ++i){
        prefix_sum[i + 1] = (prefix_sum[i] + A[i]) % M;
    }

    unordered_map<ll, int> count;
    count[0] = 1;
    ll result = 0;

    for(int i = 1; i <= N; ++i){
        ll current_sum = prefix_sum[i];
        if(count.find(current_sum) != count.end()){
            result += count[current_sum];
        }
        count[current_sum]++;
    }

    cout << result << endl;

    return 0;
}
