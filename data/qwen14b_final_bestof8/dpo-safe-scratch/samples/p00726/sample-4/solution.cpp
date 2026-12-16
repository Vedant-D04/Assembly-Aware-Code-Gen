#include <iostream>
#include <string>
#include <stack>
using namespace std;

// Function to parse the compressed string and return the ith character
char getCharAtPosition(const string& compressed, int position) {
    stack<pair<int, int>> st; // Stack to keep track of (count, start_index)
    string decoded = "";     // To store the decoded string
    int i = 0;
    
    while (i < compressed.length()) {
        if (isdigit(compressed[i])) {
            int count = 0;
            while (isdigit(compressed[i])) {
                count = count * 10 + (compressed[i] - '0');
                i++;
            }
            st.push({count, decoded.length()});
        } else if (compressed[i] == '(') {
            st.push({0, decoded.length()});
            i++;
        } else if (compressed[i] == ')') {
            auto [count, start_index] = st.top();
            st.pop();
            string repeat = decoded.substr(start_index);
            while (count > 1) {
                decoded += repeat;
                count--;
            }
            i++;
        } else {
            decoded += compressed[i];
            i++;
        }
    }

    // If the decoded string is still not long enough, decode more
    while (decoded.length() <= position) {
        string temp = decoded;
        for (auto [count, start_index] : st) {
            string repeat = decoded.substr(start_index);
            while (count > 1) {
                temp += repeat;
                count--;
            }
        }
        decoded = temp;
    }

    // Return the character at the given position, or '0' if out of bounds
    return (position < decoded.length()) ? decoded[position] : '0';
}

int main() {
    string s;
    int i;
    while (cin >> s >> i) {
        if (s == "0" && i == 0) break;
        cout << getCharAtPosition(s, i) << endl;
    }
    return 0;
}
