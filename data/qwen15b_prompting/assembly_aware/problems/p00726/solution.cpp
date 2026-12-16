#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Function to decompress a compressed genome sequence
string decompress(const string& compressed, int position) {
    if (position == 0) return "";
    
    // Split the compressed string into parts based on parentheses
    vector<string> parts;
    int start = 0;
    while (start < compressed.size()) {
        int end = compressed.find('(', start);
        if (end == string::npos) break;
        parts.push_back(compressed.substr(start, end - start));
        start = end + 1;
        
        end = compressed.find(')', start);
        if (end == string::npos) break;
        parts.push_back(compressed.substr(start, end - start));
        start = end + 1;
    }
    
    // If there's no closing parenthesis, it means the sequence is already decompressed
    if (parts.size() % 2 != 0) return compressed;
    
    // Decompress the sequence
    string result = "";
    for (int i = 0; i < parts.size(); i += 2) {
        int repeatCount = stoi(parts[i]);
        string part = parts[i + 1];
        result += string(repeatCount, part[0]);
    }
    
    // Return the i-th character
    return result[position - 1] ? result[position - 1] : "0";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    
    string compressed;
    int position;
    
    while (cin >> compressed >> position && compressed != "0 0") {
        cout << decompress(compressed, position) << endl;
    }
    
    return 0;
}
