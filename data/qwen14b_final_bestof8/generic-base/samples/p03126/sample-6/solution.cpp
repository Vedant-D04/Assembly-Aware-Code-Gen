#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    vector<int> freq(M + 1, 0);
    
    for(int i = 0; i < N; ++i) {
        int K;
        cin >> K;
        vector<bool> liked(M + 1, false);
        for(int j = 0; j < K; ++j) {
            int food;
            cin >> food;
            liked[food] = true;
        }
        for(int j = 1; j <= M; ++j) {
            if(liked[j]) ++freq[j];
        }
    }
    
    int count = 0;
    for(int i = 1; i <= M; ++i) {
        if(freq[i] == N) ++count;
    }
    
    cout << count << endl;
    return 0;
}
