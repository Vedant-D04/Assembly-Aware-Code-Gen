#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N;
    long long M;
    cin >> N >> M;
    vector<long long> A(N);
    for(auto &x : A) cin >> x;

    vector<int> prefix_mod(M, 0);
    prefix_mod[0] = 1;
    long long current_sum = 0;
    int result = 0;

    for(int i = 0; i < N; ++i) {
        current_sum = (current_sum + A[i]) % M;
        if(current_sum < 0) current_sum += M;
        result += prefix_mod[current_sum];
        prefix_mod[current_sum]++;
    }

    cout << result << endl;
    return 0;
}
