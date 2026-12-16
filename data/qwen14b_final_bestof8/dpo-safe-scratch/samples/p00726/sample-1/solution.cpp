#include <iostream>
#include <string>
#include <stack>
#include <sstream>

using namespace std;

// Function to uncompress the genome sequence
string uncompress(const string& compressed) {
    stack<pair<int, string>> st;
    int n = compressed.size();
    string result;

    for(int i = 0; i < n; ++i) {
        if(isdigit(compressed[i])) {
            int num = 0;
            while(i < n && isdigit(compressed[i])) {
                num = num * 10 + (compressed[i] - '0');
                ++i;
            }
            --i; // Adjust for the extra increment in the for loop
            if(!st.empty() && st.top().second.back() == ')') {
                // If the top of the stack is a completed segment, repeat it
                string segment;
                while(!st.empty() && st.top().second.back() != '(') {
                    auto top = st.top();
                    st.pop();
                    segment = top.second + segment;
                }
                st.pop(); // Remove the '('
                string repeated_segment;
                for(int j = 0; j < num; ++j) {
                    repeated_segment += segment;
                }
                st.push({num, repeated_segment});
            } else {
                // Otherwise, just push the number onto the stack
                st.push({num, ""});
            }
        } else if(compressed[i] == '(' || compressed[i] == ')') {
            if(compressed[i] == '(') {
                st.push({0, "("});
            }
        } else {
            // It's a character, check if we need to repeat it
            if(!st.empty() && st.top().second.back() == ')') {
                // If the top of the stack is a completed segment, repeat it
                string segment;
                while(!st.empty() && st.top().second.back() != '(') {
                    auto top = st.top();
                    st.pop();
                    segment = top.second + segment;
                }
                st.pop(); // Remove the '('
                string repeated_segment;
                for(int j = 0; j < st.top().first; ++j) {
                    repeated_segment += segment;
                }
                st.pop(); // Remove the number
                repeated_segment += compressed[i];
                st.push({0, repeated_segment});
            } else {
                // Otherwise, just add the character to the stack
                if(!st.empty() && st.top().first > 0) {
                    string repeated_segment;
                    for(int j = 0; j < st.top().first; ++j) {
                        repeated_segment += compressed[i];
                    }
                    st.pop(); // Remove the number
                    st.push({0, repeated_segment});
                } else {
                    st.push({0, string(1, compressed[i])});
                }
            }
        }
    }

    // Combine all segments in the stack into the final result
    while(!st.empty()) {
        result = st.top().second + result;
        st.pop();
    }

    return result;
}

int main() {
    string s;
    int i;
    while(cin >> s >> i) {
        if(s == "0" && i == 0) break;
        string uncompressed = uncompress(s);
        if(i >= uncompressed.size()) {
            cout << "0\n";
        } else {
            cout << uncompressed[i] << "\n";
        }
    }
    return 0;
}
