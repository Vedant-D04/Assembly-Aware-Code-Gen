#include <iostream>
#include <unordered_set>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::unordered_set<std::vector<int>> dice_faces;

    for (int i = 0; i < n; ++i) {
        std::vector<int> faces(6);
        for (int j = 0; j < 6; ++j) {
            std::cin >> faces[j];
        }
        // Sort the faces to ensure we can compare them easily
        std::sort(faces.begin(), faces.end());
        if (!dice_faces.insert(faces).second) {
            std::cout << "No\n";
            return 0;
        }
    }
    std::cout << "Yes\n";
    return 0;
}
