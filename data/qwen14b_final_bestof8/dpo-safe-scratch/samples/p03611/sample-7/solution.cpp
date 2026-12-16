#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> a(N);
    for (int &x : a) {
        cin >> x;
    }
    
    unordered_map<int, int> freq;
    for (int x : a) {
        freq[x]++;
    }
    
    int max_count = 0;
    for (auto &[key, value] : freq) {
        int current_max = value;
        if (freq.count(key + 1)) {
            current_max += freq[key + 1];
        }
        if (freq.count(key - 1)) {
            current_max += freq[key - 1];
        }
        max_count = max(max_count, current_max);
    }
    
    cout << max_count << endl;
    return 0;
}
