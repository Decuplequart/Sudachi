#include <iostream>
#include <string>

int main(){
    std::string line = "#BPM 250";
    std::string key = "#BPM ";
    std::string text;

    size_t pos = line.find("#BPM");
    if(pos != std::string::npos){
        text = line.substr(key.length());
    }

    int bpm = std::stoi(text);

    std::cout << "BPM: " << bpm << std::endl;
    
    return 0;
}