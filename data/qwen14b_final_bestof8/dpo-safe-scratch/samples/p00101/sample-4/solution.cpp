#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;
    cin.ignore(); // To ignore the newline character after reading n

    vector<string> results(n);
    for (int i = 0; i < n; ++i) {
        string line;
        getline(cin, line);

        // Replace "Hoshino" with "Hoshina"
        size_t pos = line.find("Hoshino");
        while (pos != string::npos) {
            line.replace(pos, 7, "Hoshina");
            pos = line.find("Hoshino", pos + 7);
        }

        results[i] = line;
    }

    for (const auto& result : results) {
        cout << result << endl;
    }

    return 0;
}
