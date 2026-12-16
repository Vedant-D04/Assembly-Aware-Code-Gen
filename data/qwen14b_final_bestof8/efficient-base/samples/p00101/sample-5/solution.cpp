#include <iostream>
#include <string>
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

        string search = "Hoshino";
        string replace = "Hoshina";

        size_t pos = line.find(search);
        while (pos != string::npos) {
            line.replace(pos, search.length(), replace);
            pos = line.find(search, pos + replace.length());
        }

        cout << line << '\n';
    }

    return 0;
}
