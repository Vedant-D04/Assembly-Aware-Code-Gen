#include <iostream>
#include <vector>
#include <algorithm>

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

    // Calculate the total sum of the array
    int total_sum = accumulate(a.begin(), a.end(), 0);

    // If the total sum is odd, it's impossible to achieve all elements equal to half of the total sum
    if (total_sum % 2 != 0) {
        cout << 0 << endl;
        return 0;
    }

    // Target value is half of the total sum
    target = total_sum / 2;

    // Sort the array to make it easier to find the maximum count of elements equal to the target
    sort(a.begin(), a.end());

    // Iterate through the sorted array to find the maximum count of elements equal to the target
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
