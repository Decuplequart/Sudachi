#include <iostream>
#include <fstream>
#include <string>
#include <vector>

int main(){
    std::ifstream bmsFile("test.bms");
    if(!bmsFile.is_open()){
        std::cout << "file open error" << std::endl;
        return 1;
    }
    std::string line;
    while(std::getline(bmsFile, line)){
        std::cout << line << std::endl;
    }
    return 0;
}