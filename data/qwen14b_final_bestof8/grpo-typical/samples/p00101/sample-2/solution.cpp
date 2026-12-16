#include <iostream>
#include <vector>
#include <string>

#define INPUT_FROM_FILE (0)

int main(int argc, char **argv) {
    int n;
    std::string line;

#if INPUT_FROM_FILE
    std::ifstream ifs("test.txt");
#endif

#if INPUT_FROM_FILE
    ifs >> n;
#else
    std::cin >> n;
#endif

    std::getline(std::cin, line); // Consume the newline left after reading n

    for(int i = 0; i < n; ++i) {
#if INPUT_FROM_FILE
        std::getline(ifs, line);
#else
        std::getline(std::cin, line);
#endif

        const char* str = line.c_str();
        size_t len = line.length();

        for(size_t j = 0; j <= len - 7; ++j) {
            if(str[j] == 'H' && str[j+1] == 'o' && str[j+2] == 's' &&
               str[j+3] == 'h' && str[j+4] == 'i' && str[j+5] == 'n' &&
               str[j+6] == 'o') {
                str[j+6] = 'a';
            }
        }

        std::cout << line << '\n';
    }

#if INPUT_FROM_FILE
    ifs.close();
#endif

    return 0;
}
