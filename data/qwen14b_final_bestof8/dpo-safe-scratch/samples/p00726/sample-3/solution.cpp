#include <iostream>
#include <string>
#include <stack>
using namespace std;

struct Node {
    int repeat;
    string seq;
};

int findIthCharacter(const string& compressed, int i) {
    stack<Node> stk;
    int n = compressed.size();
    int j = 0;
    while (j < n) {
        if (isdigit(compressed[j])) {
            int num = 0;
            while (j < n && isdigit(compressed[j])) {
                num = num * 10 + (compressed[j] - '0');
                j++;
            }
            if (compressed[j] == '(') {
                j++;
                int openCount = 1;
                int start = j;
                while (j < n && openCount > 0) {
                    if (compressed[j] == '(') openCount++;
                    else if (compressed[j] == ')') openCount--;
                    j++;
                }
                stk.push({num, compressed.substr(start, j - start - 1)});
            } else {
                stk.push({num, string(1, compressed[j])});
                j++;
            }
        } else {
            stk.push({1, string(1, compressed[j])});
            j++;
        }
    }

    while (!stk.empty()) {
        Node node = stk.top();
        stk.pop();
        string expanded = "";
        for (int k = 0; k < node.repeat; ++k) {
            expanded += node.seq;
        }
        if (expanded.size() <= i) {
            i -= expanded.size();
        } else {
            return expanded[i];
        }
    }

    return '0';
}

int main() {
    string compressed;
    int i;
    while (cin >> compressed >> i) {
        if (compressed == "0" && i == 0) break;
        cout << findIthCharacter(compressed, i) << endl;
    }
    return 0;
}
