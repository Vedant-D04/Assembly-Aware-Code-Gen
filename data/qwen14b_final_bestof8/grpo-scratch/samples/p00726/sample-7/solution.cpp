#include <iostream>
#include <string>
#include <vector>
#include <stack>

using namespace std;

pair<int, int> parseNumber(const string& s, int pos) {
    int num = 0;
    while (pos < s.size() && isdigit(s[pos])) {
        num = num * 10 + (s[pos] - '0');
        pos++;
    }
    return {num, pos};
}

int decompressAndFind(const string& compressed, int index) {
    stack<pair<int, int>> st; // {repeat count, current position in the decompressed string}
    string currentSeq;
    int currentPos = 0;

    for (int i = 0; i < compressed.size(); ) {
        if (isdigit(compressed[i])) {
            auto [num, newPos] = parseNumber(compressed, i);
            st.push({num, currentPos});
            i = newPos;
        } else if (compressed[i] == '(') {
            st.push({-1, currentPos});
            currentPos = 0;
            i++;
        } else if (compressed[i] == ')') {
            auto [num, startPos] = st.top();
            st.pop();
            string seq = currentSeq.substr(startPos);
            currentSeq.erase(currentSeq.begin() + startPos, currentSeq.end());
            if (num == -1) {
                num = st.top().first;
                st.pop();
            }
            for (int j = 0; j < num; ++j) {
                currentSeq += seq;
            }
            i++;
        } else {
            currentSeq += compressed[i];
            if (currentPos <= index && index < currentPos + (int)currentSeq.size()) {
                return compressed[i];
            }
            currentPos++;
            i++;
        }
    }

    return 0;
}

int main() {
    string s;
    int i;
    while (cin >> s >> i && !(s == "0" && i == 0)) {
        if (i >= 0 && i < 1000000) {
            int result = decompressAndFind(s, i);
            cout << result << endl;
        } else {
            cout << 0 << endl;
        }
    }
    return 0;
}
