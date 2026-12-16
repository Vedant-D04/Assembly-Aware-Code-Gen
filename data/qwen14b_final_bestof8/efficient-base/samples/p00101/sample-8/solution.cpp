#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    cin.ignore(); // Consume the newline character after the integer

    while (n--) {
        string text;
        getline(cin, text);

        // Replace "Hoshino" with "Hoshina"
        size_t pos = text.find("Hoshino");
        while (pos != string::npos) {
            text.replace(pos, 7, "Hoshina");
            pos = text.find("Hoshino", pos + 7);
        }

        cout << text << '\n';
    }

    return 0;
}
