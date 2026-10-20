#include <iostream>
#include <string>
#include <vector>

using namespace std;

string processString(const string& s) {
    string result;
    for (char c : s) {
        if (c == 'A') {
            result += "BB";
        } else {
            result += "AA";
        }
    }
    return result;
}

bool canTransform(const string& s, int a, int b, const string& t, int c, int d) {
    string subS = s.substr(a - 1, b - a + 1);
    string subT = t.substr(c - 1, d - c + 1);

    // Process both substrings
    string processedS = processString(subS);
    string processedT = processString(subT);

    // Check if processedS can be transformed into processedT
    while (processedS.size() > 0 && processedT.size() > 0) {
        if (processedS.find(processedT) != string::npos) {
            return true;
        }
        // Remove AAA or BBB from the end of processedS
        if (processedS.size() >= 3 && (processedS.substr(processedS.size() - 3) == "AAA" || processedS.substr(processedS.size() - 3) == "BBB")) {
            processedS.resize(processedS.size() - 3);
        } else {
            break;
        }
    }

    return false;
}

int main() {
    string S, T;
    cin >> S >> T;
    int q;
    cin >> q;
    vector<vector<int>> queries(q, vector<int>(4));
    for (int i = 0; i < q; ++i) {
        cin >> queries[i][0] >> queries[i][1] >> queries[i][2] >> queries[i][3];
    }

    for (const auto& query : queries) {
        if (canTransform(S, query[0], query[1], T, query[2], query[3])) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }

    return 0;
}
