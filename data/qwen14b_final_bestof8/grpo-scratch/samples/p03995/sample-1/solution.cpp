#include <iostream>
#include <vector>
#include <map>
using namespace std;

int main() {
    int R, C;
    cin >> R >> C;
    int N;
    cin >> N;
    
    // Use maps to store the values and their positions
    map<pair<int, int>, long long> values;
    for (int i = 0; i < N; ++i) {
        int r, c;
        long long a;
        cin >> r >> c >> a;
        values[{r, c}] = a;
    }
    
    // Check consistency of the differences
    for (int r = 1; r <= R; ++r) {
        for (int c = 1; c <= C; ++c) {
            if (values.find({r, c}) == values.end()) continue;
            
            // Get the current value
            long long cur_val = values[{r, c}];
            
            // Check with the cell below
            if (r + 1 <= R && values.find({r + 1, c}) != values.end()) {
                long long diff_row = cur_val - values[{r + 1, c}];
                for (int rr = r + 2; rr <= R; ++rr) {
                    if (values.find({rr, c}) != values.end()) {
                        if (cur_val - values[{rr, c}] != diff_row) {
                            cout << "No" << endl;
                            return 0;
                        }
                    }
                }
            }
            
            // Check with the cell to the right
            if (c + 1 <= C && values.find({r, c + 1}) != values.end()) {
                long long diff_col = cur_val - values[{r, c + 1}];
                for (int cc = c + 2; cc <= C; ++cc) {
                    if (values.find({r, cc}) != values.end()) {
                        if (cur_val - values[{r, cc}] != diff_col) {
                            cout << "No" << endl;
                            return 0;
                        }
                    }
                }
            }
        }
    }
    
    cout << "Yes" << endl;
    return 0;
}
