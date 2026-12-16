#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = s.size();
    if (n % 2 == 0) {
        cout << "Second\n";
    } else {
        cout << "First\n";
    }

    return 0;
}
