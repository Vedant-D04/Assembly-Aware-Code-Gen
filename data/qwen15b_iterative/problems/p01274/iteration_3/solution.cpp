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
        int total_damage = 0;

        // Sort spells by damage in descending order
        std::sort(spells.begin(), spells.end(), [](const Spell& a, const Spell& b) {
            return a.damage > b.damage;
        });

        // Process spells in descending order of damage
        for (const auto& spell : spells) {
            if (spell.target == "Single") {
                min_mp += spell.mp;
                hp[std::stoi(spell.name)] -= spell.damage;
            } else {
                min_mp += spell.mp * n;
                for (int i = 0; i < n; ++i) {
                    hp[i] -= spell.damage;
                }
            }
            total_damage += spell.mp * n * spell.damage;
        }

        // Calculate the minimum magic power needed to defeat all monsters
        min_mp += total_damage / n;

        std::cout << min_mp << std::endl;
    }

    return 0;
}
