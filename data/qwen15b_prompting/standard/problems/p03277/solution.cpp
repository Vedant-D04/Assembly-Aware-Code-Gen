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

    vector<int> m(n * (n + 1) / 2);
    int index = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i; j < n; ++j) {
            sort(a.begin() + i, a.begin() + j + 1);
            m[index++] = a[(j - i + 1) / 2];
        }
    }

    nth_element(m.begin(), m.begin() + m.size() / 2, m.end());
    cout << m[m.size() / 2] << endl;

    return 0;
}
