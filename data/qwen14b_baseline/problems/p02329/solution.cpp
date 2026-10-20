#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

typedef long long ll;

int main() {
    int N;
    ll V;
    cin >> N >> V;

    vector<ll> A(N), B(N), C(N), D(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    for (int i = 0; i < N; ++i) {
        cin >> B[i];
    }
    for (int i = 0; i < N; ++i) {
        cin >> C[i];
    }
    for (int i = 0; i < N; ++i) {
        cin >> D[i];
    }

    unordered_map<ll, int> sumAB;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            sumAB[A[i] + B[j]]++;
        }
    }

    ll count = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            ll target = V - (C[i] + D[j]);
            if (sumAB.find(target) != sumAB.end()) {
                count += sumAB[target];
            }
        }
    }

    cout << count << endl;

    return 0;
}
