#include <iostream>
#include <string>
using namespace std;

int main() {
    int n;
    cin >> n;
    cin.ignore(); // To ignore the newline character after reading n

    while (n--) {
        string line;
        getline(cin, line);

        // Replace "Hoshino" with "Hoshina"
        size_t pos = line.find("Hoshino");
        while (pos != string::npos) {
            line.replace(pos, 7, "Hoshina");
            pos = line.find("Hoshino", pos + 7);
        }

        cout << line << endl;
    }

    return 0;
}
