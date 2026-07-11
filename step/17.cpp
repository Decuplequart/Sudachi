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
        std::cout << "File couldn't open" << std::endl;
        return 1;
    }
    std::vector<Note> notes;
    for(const auto& line : data){
        std::string measure_str = line.substr(1, 3);
        int measure = std::stoi(measure_str);
        std::string channel_str = line.substr(4, 2);
        int channel = std::stoi(channel_str);
        size_t pos = line.find(':');
        std::string notes_str = line.substr(pos + 1);
        std::string temp;
        int measureTime = 4000;
        int objTime = measureTime / (notes_str.length() / 2);
        int measureOffset = (measure - 1) * measureTime;

        for(int i = 0; i < notes_str.length(); i += 2){
            temp = notes_str.substr(i, 2);
            if(temp != "00"){
                notes.push_back({measure, channel - 10, measureOffset + i / 2 * objTime});
            }
        }
    }
    
    for(const auto& note : notes){
        std::cout << "measure: " << note.measure << ", lane: " << note.lane << ", timing: " << note.timing << std::endl;
    }
    
    return 0;
}