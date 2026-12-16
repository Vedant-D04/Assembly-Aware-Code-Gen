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

    // Sort the array
    sort(a.begin(), a.end());

    // Calculate the median
    int mid = n / 2;
    if (n % 2 == 0) {
        cout << (a[mid] + a[mid - 1]) / 2.0;
    } else {
        cout << a[mid];
    }

    return 0;
}
