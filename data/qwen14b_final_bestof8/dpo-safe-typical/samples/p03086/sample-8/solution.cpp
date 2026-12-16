#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    int max_length = 0;
    int current_length = 0;

    for (char c : s) {
        if (c == 'A' || c == 'C' || c == 'G' || c == 'T') {
            current_length++;
        } else {
            max_length = max(max_length, current_length);
            current_length = 0;
        }
    }
    max_length = max(max_length, current_length);
    cout << max_length << '\n';
    return 0;
}
