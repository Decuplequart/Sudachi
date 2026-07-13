#include <iostream>
#include <fstream>
#include <string>
#include <vector>

struct Note{
    int measure;
    int lane;
    int timing;
};

int main(){
    std::ifstream bmsFile("test.bms");
    if(!bmsFile.is_open()){
        std::cout << "file open error" << std::endl;
        return 1;
    }
    std::string line, temp;
    int bpm;
    while(std::getline(bmsFile, line)){
        size_t find_title = line.find("#TITLE ");
        size_t find_bpm = line.find("#BPM");
        size_t find_chart = line.find(":");
        if(find_title != std::string::npos){
            temp = line.substr(line.find(" ") + 1);
            std::cout << "TITLE: " << temp << std::endl;
        }
        if(find_bpm != std::string::npos){
            temp = line.substr(line.find(" ") + 1);
            bpm = std::stoi(temp);
            std::cout << "BPM: " << bpm << std::endl;
        }
        if(find_chart != std::string::npos){
            //humen wo yomu tokoro
        }
    }
    return 0;
}