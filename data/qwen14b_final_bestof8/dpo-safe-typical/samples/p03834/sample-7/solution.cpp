#include <iostream>
#include <string>

using namespace std;

int main() {
    string s;
    cin >> s;
    s[5] = ' ';  // Replace comma at position 5 with a space
    s[13] = ' '; // Replace comma at position 13 with a space
    cout << s << '\n';
}
