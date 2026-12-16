#include <iostream>
#include <iomanip>
#include <vector>
#include <set>
#include <algorithm>
#include <string>
#include <sstream>

#define INPUT_FROM_FILE (0) 
#if INPUT_FROM_FILE
#include <fstream>
#endif

int main(int argc, char **argv){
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

    for(int i = 0; i < n; i++){
#if INPUT_FROM_FILE
        std::getline(ifs, buf);
#else
        std::getline(std::cin, buf);
#endif
        size_t pos = 0;
        while (true) {
            pos = buf.find("Hoshino", pos);
            if (pos == std::string::npos) {
                break;
            }
            buf.replace(pos, 7, "Hoshina");
            pos += 7;
        }
        std::cout << buf << '\n';
    }

#if INPUT_FROM_FILE
    ifs.close();
#endif
    return 0;
}
