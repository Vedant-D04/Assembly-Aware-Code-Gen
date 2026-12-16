#include <cstdio>
#include <cmath>

int main() {
    int max_n_cube = std::cbrt(151200);
    int max_n_tetra = std::cbrt(151200 * 6);

    int cubes[max_n_cube + 1];
    int tetras[max_n_tetra + 1];

    for (int i = 0; i <= max_n_cube; ++i) {
        cubes[i] = i * i * i;
    }

    for (int i = 0; i <= max_n_tetra; ++i) {
        tetras[i] = i * (i + 1) * (i + 2) / 6;
    }

    int num;
    while (scanf("%d", &num) == 1 && num > 0) {
        int result = 0;
        for (int i = 0; i <= max_n_cube; ++i) {
            int cube = cubes[i];
            if (cube > num) break;
            for (int j = 0; j <= max_n_tetra; ++j) {
                int tetra = tetras[j];
                if (cube + tetra > num) break;
                result = std::max(result, cube + tetra);
            }
        }
        printf("%d\n", result);
    }
    return 0;
}
