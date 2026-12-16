#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    int Q;
    cin >> Q;
    
    vector<int> operations(Q);
    for(int i = 0; i < Q; ++i) {
        cin >> operations[i];
    }
    
    // If the number of operations is less than N*M, it's impossible to make all arrays identical
    if(Q < N * M) {
        cout << "No" << endl;
        return 0;
    }
    
    // Count the frequency of each operation
    unordered_map<int, int> freq;
    for(int a : operations) {
        freq[a]++;
    }
    
    // Check if we can distribute the operations evenly among the N arrays
    for(auto &p : freq) {
        if(p.second % N != 0) {
            cout << "No" << endl;
            return 0;
        }
    }
    
    cout << "Yes" << endl;
    return 0;
}
