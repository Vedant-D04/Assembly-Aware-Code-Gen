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

    // Sort the array first
    sort(a.begin(), a.end());

    // Calculate the number of elements in the middle
    int mid = n % 2 == 0 ? n / 2 : (n + 1) / 2;

    // Extract the middle elements
    vector<int> middleElements(mid);
    copy(a.begin() + mid - 1, a.begin() + mid, middleElements.begin());

    // Find the median of the middle elements
    nth_element(middleElements.begin(), middleElements.begin() + mid / 2, middleElements.end());
    int median = middleElements[mid / 2];

    cout << median << endl;

    return 0;
}
