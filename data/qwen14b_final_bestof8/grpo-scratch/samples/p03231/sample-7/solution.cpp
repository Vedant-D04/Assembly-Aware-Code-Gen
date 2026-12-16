#include <iostream>
#include <string>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    // Function to check if a length `L` can form a good string
    auto can_form_good_string = [&](int L) {
        if (L % N != 0 || L % M != 0) return false;
        int LN = L / N;
        int LM = L / M;
        
        vector<char> X(L);
        for (int i = 0; i < N; ++i) {
            X[i * LN] = S[i];
        }
        for (int i = 0; i < M; ++i) {
            X[i * LM] = T[i];
        }
        
        string formed_S, formed_T;
        for (int i = 0; i < N; ++i) {
            formed_S += X[i * LN];
        }
        for (int i = 0; i < M; ++i) {
            formed_T += X[i * LM];
        }
        
        return formed_S == S && formed_T == T;
    };

    // Binary search for the smallest L that can form a good string
    int L = lcm(N, M);
    if (!can_form_good_string(L)) {
        cout << -1 << endl;
    } else {
        cout << L << endl;
    }

    return 0;
}
