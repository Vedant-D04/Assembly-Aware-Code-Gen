#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::unordered_set<std::string> diceSet;

    for (int i = 0; i < n; ++i) {
        std::vector<int> faces(6);
        for (auto &face : faces) {
            std::cin >> face;
        }
        std::sort(faces.begin(), faces.end());
        std::string sortedFaces = "";
        for (const auto &face : faces) {
            sortedFaces += std::to_string(face) + ",";
        }
        if (!diceSet.insert(sortedFaces).second) {
            std::cout << "No\n";
            return 0;
        }
    }
    std::cout << "Yes\n";
    return 0;
}
