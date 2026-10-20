#include <iostream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <string>
#include <algorithm>

using namespace std;

// Define the Kan-characters in Kan-order
vector<string> kan_chars = {
    "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m",
    "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z",
    "ld", "mb", "mp", "nc", "nd", "ng", "nt", "nw", "ps", "qu", "cw", "ts"
};

// Function to find the index of a Kan-character in the Kan-order
int find_kan_char_index(const string& kan_char) {
    for (size_t i = 0; i < kan_chars.size(); ++i) {
        if (kan_chars[i] == kan_char) {
            return i;
        }
    }
    return -1;
}

// Function to parse a line into Kan-characters
vector<string> parse_line(const string& line) {
    vector<string> result;
    string current;
    for (char c : line) {
        if (c == ' ') {
            if (!current.empty()) {
                result.push_back(current);
                current.clear();
            }
        } else {
            current += c;
            if (find_kan_char_index(current) != -1) {
                result.push_back(current);
                current.clear();
            }
        }
    }
    if (!current.empty()) {
        result.push_back(current);
    }
    return result;
}

int main() {
    int n;
    cin >> n;
    cin.ignore();

    // Map to store the count of each pair
    unordered_map<string, unordered_map<string, int>> pair_count;

    // Read each line and parse it
    for (int i = 0; i < n; ++i) {
        string line;
        getline(cin, line);
        vector<string> kan_chars_in_line = parse_line(line);

        for (size_t j = 0; j < kan_chars_in_line.size() - 1; ++j) {
            string first = kan_chars_in_line[j];
            string second = kan_chars_in_line[j + 1];
            pair_count[first][second]++;
        }
    }

    // Output the results
    for (const string& kan_char : kan_chars) {
        string most_frequent_second = "a";
        int max_count = 0;

        for (const auto& pair : pair_count[kan_char]) {
            if (pair.second > max_count || (pair.second == max_count && find_kan_char_index(pair.first) < find_kan_char_index(most_frequent_second))) {
                most_frequent_second = pair.first;
                max_count = pair.second;
            }
        }

        cout << kan_char << " " << most_frequent_second << " " << max_count << endl;
    }

    return 0;
}
