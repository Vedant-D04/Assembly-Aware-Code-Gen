#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    cin.ignore(); // Consume the newline character after reading n

    vector<string> results(n);

    for (int i = 0; i < n; ++i) {
        string line;
        getline(cin, line);

        size_t pos = line.find("Hoshino");
        while (pos != string::npos) {
            line.replace(pos, 7, "Hoshina");
            pos = line.find("Hoshino", pos + 7);
        }

        results[i] = line;
    }

    for (const auto& result : results) {
        cout << result << '\n';
    }

    return 0;
}
