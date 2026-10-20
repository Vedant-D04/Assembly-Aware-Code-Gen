#include <iostream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;

unordered_map<string, vector<string>> groups;
unordered_set<string> visited;

void resolveGroup(const string& group, unordered_set<string>& members) {
    if (visited.count(group)) return;
    visited.insert(group);
    for (const auto& member : groups[group]) {
        if (groups.count(member)) {
            resolveGroup(member, members);
        } else {
            members.insert(member);
        }
    }
}

int main() {
    string line;
    while (getline(cin, line)) {
        if (line == "0") break;
        int n = stoi(line);
        groups.clear();
        visited.clear();
        
        for (int i = 0; i < n; ++i) {
            getline(cin, line);
            size_t colonPos = line.find(':');
            string groupName = line.substr(0, colonPos);
            string membersStr = line.substr(colonPos + 1, line.size() - colonPos - 2);
            stringstream ss(membersStr);
            string member;
            while (getline(ss, member, ',')) {
                groups[groupName].push_back(member);
            }
        }
        
        unordered_set<string> members;
        resolveGroup(groups.begin()->first, members);
        cout << members.size() << endl;
    }
    return 0;
}
