#include <iostream>
#include <string>
#include <stack>
#include <vector>
#include <sstream>

using namespace std;

string expand(const string &s) {
    stack<int> repeatStack;
    stack<string> seqStack;
    string result = "";
    stringstream ss(s);
    char ch;
    
    while (ss >> ch) {
        if (isdigit(ch)) {
            int num = ch - '0';
            while (isdigit(ss.peek())) {
                ss >> ch;
                num = num * 10 + (ch - '0');
            }
            repeatStack.push(num);
        } else if (isalpha(ch)) {
            string seq = "";
            seq += ch;
            while (isalpha(ss.peek())) {
                ss >> ch;
                seq += ch;
            }
            if (!repeatStack.empty()) {
                int repeat = repeatStack.top();
                repeatStack.pop();
                string repeatedSeq = "";
                for (int j = 0; j < repeat; ++j) {
                    repeatedSeq += seq;
                }
                if (!seqStack.empty()) {
                    seqStack.top() += repeatedSeq;
                } else {
                    result += repeatedSeq;
                }
            } else {
                if (!seqStack.empty()) {
                    seqStack.top() += seq;
                } else {
                    result += seq;
                }
            }
        } else if (ch == '(') {
            seqStack.push("");
        } else if (ch == ')') {
            string innerSeq = seqStack.top();
            seqStack.pop();
            if (!repeatStack.empty()) {
                int repeat = repeatStack.top();
                repeatStack.pop();
                string repeatedSeq = "";
                for (int j = 0; j < repeat; ++j) {
                    repeatedSeq += innerSeq;
                }
                if (!seqStack.empty()) {
                    seqStack.top() += repeatedSeq;
                } else {
                    result += repeatedSeq;
                }
            } else {
                if (!seqStack.empty()) {
                    seqStack.top() += innerSeq;
                } else {
                    result += innerSeq;
                }
            }
        }
    }
    return result;
}

int main() {
    string s;
    int i;
    while (cin >> s >> i) {
        if (s == "0" && i == 0) break;
        string expanded = expand(s);
        if (i >= expanded.size()) {
            cout << "0" << endl;
        } else {
            cout << expanded[i] << endl;
        }
    }
    return 0;
}
