#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

int decompress_and_get_char(const string& compressed, int index) {
    if (index < 0) return 0;
    
    vector<pair<int, int>> stack; // pair<start_index, repeat_count>
    string current_str;
    int i = 0;
    while (i < compressed.size()) {
        if (isdigit(compressed[i])) {
            int repeat_count = 0;
            while (i < compressed.size() && isdigit(compressed[i])) {
                repeat_count = repeat_count * 10 + (compressed[i] - '0');
                i++;
            }
            if (i >= compressed.size() || compressed[i] != '(') {
                // Single character repetition
                if (repeat_count > index) {
                    return compressed[i - 1];
                } else {
                    index -= repeat_count;
                }
            } else {
                // Substring repetition
                stack.push_back({current_str.size(), repeat_count});
                i++; // Skip '('
            }
        } else if (compressed[i] == ')') {
            auto [start_index, repeat_count] = stack.back();
            stack.pop_back();
            string sub_str = current_str.substr(start_index);
            if (repeat_count > index) {
                int sub_index = index % sub_str.size();
                return decompress_and_get_char(sub_str, sub_index);
            } else {
                index -= repeat_count * sub_str.size();
            }
        } else {
            current_str += compressed[i];
            if (i >= index) {
                return compressed[i];
            }
            i++;
        }
    }
    return 0;
}

int main() {
    string compressed;
    int index;
    while (cin >> compressed >> index) {
        if (compressed == "0" && index == 0) break;
        cout << decompress_and_get_char(compressed, index) << endl;
    }
    return 0;
}
