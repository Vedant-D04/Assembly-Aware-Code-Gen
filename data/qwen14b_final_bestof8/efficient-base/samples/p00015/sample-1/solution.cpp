#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

void addLargeNumbers(const string& a, const string& b) {
    int carry = 0;
    string result;
    result.reserve(max(a.size(), b.size()) + 1);

    auto it1 = a.rbegin();
    auto it2 = b.rbegin();

    while (it1 != a.rend() || it2 != b.rend() || carry) {
        int digit1 = it1 != a.rend() ? *it1 - '0' : 0;
        int digit2 = it2 != b.rend() ? *it2 - '0' : 0;
        int sum = digit1 + digit2 + carry;
        carry = sum / 10;
        result.push_back(sum % 10 + '0');
        if (it1 != a.rend()) ++it1;
        if (it2 != b.rend()) ++it2;
    }

    if (result.size() > 80) {
        cout << "overflow\n";
    } else {
        reverse(result.begin(), result.end());
        cout << result << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    while (N--) {
        string num1, num2;
        cin >> num1 >> num2;
        addLargeNumbers(num1, num2);
    }

    return 0;
}
