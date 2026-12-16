#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n, m, q;
    cin >> n >> m >> q;
    vector<int> aa(q);
    for(int i = 0; i < q; i++) {
        cin >> aa[i];
        aa[i]--;
    }

    // Track the number of occurrences of each element
    vector<int> count(m, 0);
    for(int i = 0; i < q; i++) {
        count[aa[i]]++;
    }

    // Check if each element appears at least n times
    for(int i = 0; i < m; i++) {
        if(count[i] < n) {
            cout << "No" << '\n';
            return 0;
        }
    }

    // Track the last position each element was moved
    vector<int> last_pos(m, -1);
    for(int i = q - 1; i >= 0; i--) {
        last_pos[aa[i]] = i;
    }

    // Check if the first element moved by each array is the same
    int first_element = -1;
    for(int i = 0; i < q; i++) {
        if(last_pos[aa[i]] == i) {
            if(first_element == -1) {
                first_element = aa[i];
            } else if(first_element != aa[i]) {
                cout << "No" << '\n';
                return 0;
            }
        }
    }

    // If we reach here, it means all arrays can be made identical
    cout << "Yes" << '\n';
    return 0;
}
