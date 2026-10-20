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
    
    // Count the frequency of each operation
    unordered_map<int, int> freq;
    for(int op : operations) {
        freq[op]++;
    }
    
    // Check if we can make all arrays the same
    bool possible = true;
    for(auto& [num, count] : freq) {
        if(count % N != 0) {
            possible = false;
            break;
        }
    }
    
    if(possible) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
