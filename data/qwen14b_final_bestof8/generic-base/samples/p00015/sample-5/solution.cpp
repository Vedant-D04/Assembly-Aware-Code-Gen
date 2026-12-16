#include <iostream>
#include <vector>
#include <string>

using namespace std;

vector<string> split(const string &s, char delimiter) {
    vector<string> tokens;
    string token;
    for (char c : s) {
        if (c == delimiter) {
            tokens.push_back(token);
            token.clear();
        } else {
            token += c;
        }
    }
    if (!token.empty()) {
        tokens.push_back(token);
    }
    return tokens;
}

void addLargeNumbers(const string &a, const string &b) {
    int carry = 0;
    string result;
    int i = a.size() - 1;
    int j = b.size() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        carry = sum / 10;
        result += to_string(sum % 10);
    }

    if (result.size() > 80) {
        cout << "overflow\n";
    } else {
        reverse(result.begin(), result.end());
        cout << result << "\n";
    }
}

int main() {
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
