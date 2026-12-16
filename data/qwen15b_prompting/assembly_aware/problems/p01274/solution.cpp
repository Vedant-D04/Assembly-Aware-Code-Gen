#include <iostream>
#include <vector>
#include <algorithm>

struct Spell {
    std::string name;
    int mp;
    std::string target;
    int damage;
};

int main() {
    while (true) {
        int n;
        std::cin >> n;
        if (n == 0) break;

        std::vector<int> hp(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> hp[i];
        }

        int m;
        std::cin >> m;
        std::vector<Spell> spells(m);
        for (int i = 0; i < m; ++i) {
            std::cin >> spells[i].name >> spells[i].mp >> spells[i].target >> spells[i].damage;
        }

        int min_mp = 0;
        for (const auto& spell : spells) {
            if (spell.target == "Single") {
                min_mp += spell.mp;
                hp[std::find(hp.begin(), hp.end(), hp[hp.size() - 1] - spell.damage) - hp.begin()] -= spell.damage;
            } else {
                min_mp += spell.mp;
                for (int i = 0; i < n; ++i) {
                    hp[i] -= spell.damage;
                }
            }
        }

        std::cout << min_mp << std::endl;
    }

    return 0;
}
