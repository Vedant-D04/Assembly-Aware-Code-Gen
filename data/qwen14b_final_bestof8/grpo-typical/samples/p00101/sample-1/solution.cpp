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

void replaceHoshino(std::string &buf) {
    const std::string target = "Hoshino";
    const std::string replacement = "Hoshina";
    size_t pos = 0;
    while ((pos = buf.find(target, pos)) != std::string::npos) {
        buf.replace(pos, target.length(), replacement);
        pos += replacement.length();
    }
}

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
        replaceHoshino(buf);
        std::cout << buf << '\n';
    }

#if INPUT_FROM_FILE
    //fclose(fp);
#endif
    return 0;
}
