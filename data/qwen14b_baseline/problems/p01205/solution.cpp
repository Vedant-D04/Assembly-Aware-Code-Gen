#include <iostream>
#include <vector>

using namespace std;

vector<int> convert(const vector<int>& L, int M) {
    int N = L.size();
    vector<int> K(N + M - 1, 0);
    
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            if (L[i] & (1 << j)) {
                K[i + j] = 1;
            }
        }
    }
    
    return K;
}

bool check(const vector<int>& L, const vector<int>& K, int M) {
    int N = L.size();
    vector<int> reconstructed(N, 0);
    
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            if (K[i + j]) {
                reconstructed[i] |= (1 << j);
            }
        }
    }
    
    return reconstructed == L;
}

int main() {
    int N, M;
    while (cin >> N >> M) {
        if (N == 0 && M == 0) break;
        
        vector<int> L(N);
        for (int i = 0; i < N; ++i) {
            cin >> L[i];
        }
        
        vector<int> K = convert(L, M);
        
        if (check(L, K, M)) {
            for (int bit : K) {
                cout << bit;
            }
            cout << endl;
        } else {
            cout << "Goofy" << endl;
        }
    }
    
    return 0;
}
