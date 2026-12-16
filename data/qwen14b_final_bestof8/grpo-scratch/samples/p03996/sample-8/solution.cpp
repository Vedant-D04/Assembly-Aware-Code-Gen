#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    int Q;
    cin >> Q;
    
    vector<int> operations(Q);
    for (int i = 0; i < Q; ++i) {
        cin >> operations[i];
    }
    
    // Check if all operations are the same
    bool all_same = true;
    for (int i = 1; i < Q; ++i) {
        if (operations[i] != operations[0]) {
            all_same = false;
            break;
        }
    }
    
    // If all operations are the same, we can make all arrays the same
    if (all_same) {
        cout << "Yes" << endl;
        return 0;
    }
    
    // Check if there is at least one operation that moves each element to the front
    unordered_map<int, int> count_map;
    for (int op : operations) {
        count_map[op]++;
    }
    
    bool valid = true;
    for (int i = 1; i <= M; ++i) {
        if (count_map[i] < N) {
            valid = false;
            break;
        }
    }
    
    if (valid) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
