#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    int max_count = 0;
    int current_sum = 0;
    int target = 0;

    for (int i = 0; i < n; ++i) {
        current_sum += a[i];
        if (current_sum == target) {
            max_count++;
        }
        if (current_sum > target) {
            current_sum -= target;
        } else {
            target -= current_sum;
        }
    }

    cout << max_count << endl;

    return 0;
}
