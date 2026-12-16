#include <iostream>
#include <string>
#include <sstream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    cin.ignore(); // Consume the newline after the number of datasets

    while (n--) {
        string line;
        getline(cin, line);

        // Find and replace "Hoshino" with "Hoshina"
        size_t pos = 0;
        while ((pos = line.find("Hoshino", pos)) != string::npos) {
            line.replace(pos, 7, "Hoshina");
            pos += 7; // Move past the replaced text
        }

        cout << line << '\n';
    }

    return 0;
}
