#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    int N, Q;
    cin >> N >> Q;
    string s;
    cin >> s;
    
    vector<int> golem_count(N, 1); // Initially, one golem on each square
    
    for (int i = 0; i < Q; ++i) {
        char t, d;
        cin >> t >> d;
        
        vector<int> new_golem_count(N, 0);
        
        for (int j = 0; j < N; ++j) {
            if (s[j] == t) {
                if (d == 'L' && j > 0) {
                    new_golem_count[j - 1] += golem_count[j];
                } else if (d == 'R' && j < N - 1) {
                    new_golem_count[j + 1] += golem_count[j];
                }
            } else {
                new_golem_count[j] += golem_count[j];
            }
        }
        
        golem_count = new_golem_count;
    }
    
    int total_golems = 0;
    for (int count : golem_count) {
        total_golems += count;
    }
    
    cout << total_golems << endl;
    
    return 0;
}
