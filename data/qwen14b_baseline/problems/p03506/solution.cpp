#include <iostream>
#include <vector>
using namespace std;

int main() {
    long long N, Q;
    cin >> N >> Q;
    
    while (Q--) {
        long long v, w;
        cin >> v >> w;
        
        // Ensure v is always less than w
        if (v > w) swap(v, w);
        
        // Calculate the level difference
        long long level_diff = w / N - v / N;
        
        // Move w up the tree until it's on the same level as v
        w -= level_diff * N;
        
        // Now find the LCA by moving both v and w upwards until they meet
        while (v != w) {
            v /= N;
            w /= N;
        }
        
        cout << v << "\n";
    }
    
    return 0;
}
