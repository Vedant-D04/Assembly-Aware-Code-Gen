#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

void addLargeNumbers(const string& a, const string& b) {
    if (a.size() > 100 || b.size() > 100) {
        cout << "overflow\n";
        return;
    }

    int maxSize = max(a.size(), b.size());
    string result(maxSize + 1, '0');
    int carry = 0;

    for (int i = 0; i < maxSize; ++i) {
        int digitA = (i < a.size()) ? a[a.size() - 1 - i] - '0' : 0;
        int digitB = (i < b.size()) ? b[b.size() - 1 - i] - '0' : 0;
        int sum = digitA + digitB + carry;
        result[maxSize - i] = (sum % 10) + '0';
        carry = sum / 10;
    }

    if (carry) {
        result[0] = carry + '0';
    } else {
        result.erase(0, 1);
    }

    if (result.size() > 100) {
        cout << "overflow\n";
    } else {
        cout << result << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    cin.ignore();

    while (N--) {
        string a, b;
        getline(cin, a);
        getline(cin, b);
        addLargeNumbers(a, b);
    }

    return 0;
}
