#include <iostream>
#include <string>
#include <sstream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    cin.ignore(); // Consume the newline after reading n

    while (n--) {
        string line;
        getline(cin, line);

        size_t pos = line.find("Hoshino");
        while (pos != string::npos) {
            line.replace(pos, 7, "Hoshina");
            pos = line.find("Hoshino", pos + 7);
        }

        cout << line << '\n';
    }

    return 0;
}
