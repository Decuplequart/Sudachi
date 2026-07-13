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
    std::string line, temp;
    while(std::getline(bmsFile, line)){
        size_t find_title = line.find("#TITLE ");
        size_t find_bpm = line.find("#BPM");
        if(find_title != std::string::npos){
            temp = line.substr(line.find(" ") + 1);
            std::cout << "TITLE: " << temp << std::endl;
        }
        if(find_bpm != std::string::npos){
            temp = line.substr(line.find(" ") + 1);
            std::cout << "BPM: " << std::stoi(temp) << std::endl;
        }
    }
    return 0;
}