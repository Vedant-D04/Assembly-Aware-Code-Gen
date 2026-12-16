#include <iostream>
#include <vector>
#include <string>

#define INPUT_FROM_FILE (0)
#if INPUT_FROM_FILE
#include <fstream>
#endif

int main(int argc, char **argv) {
    int n;
    std::string buf;

#if INPUT_FROM_FILE
    std::ifstream ifs("test.txt");
#endif

#if INPUT_FROM_FILE
    ifs >> n;
#else
    std::cin >> n;
#endif

#if INPUT_FROM_FILE
    std::getline(ifs, buf);
#else
    std::getline(std::cin, buf);
#endif

    for(int i = 0; i < n; i++) {
#if INPUT_FROM_FILE
        std::getline(ifs, buf);
#else
        std::getline(std::cin, buf);
#endif

        const std::string target = "Hoshino";
        const std::string replacement = "Hoshina";
        size_t pos = buf.find(target);

        while (pos != std::string::npos) {
            buf.replace(pos, target.length(), replacement);
            pos = buf.find(target, pos + replacement.length());
        }

        std::cout << buf << '\n';
    }

#if INPUT_FROM_FILE
    ifs.close();
#endif

    return 0;
}
