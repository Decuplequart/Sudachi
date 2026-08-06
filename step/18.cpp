#include <iostream>
#include <fstream>
#include <string>
#include <vector>

struct Note{
    int measure;
    int lane;
    int timing;
};

struct BMS{
    std::string title;
    int bpm;
    std::vector<Note> notes;
};

int channel2Lane(int channel){
    return channel - 10;
}

std::string parseTitle(const std::string& line){
    return line.substr(line.find(" ") + 1);
}

double parseBPM(
    const std::string& line
){
    return std::stod(
        line.substr(line.find(" ") + 1)
    );
}

void parseChart(
    const std::string& line,
    std::vector<Note>& notes
){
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

    for (int i = 0; i < notes_str.length(); i += 2){
        temp = notes_str.substr(i, 2);
        if (temp != "00"){
            notes.push_back({measure, channel2Lane(channel), measureOffset + i / 2 * objTime});
        }
    }
}

int main(){
    std::ifstream bmsFile("test.bms");
    if(!bmsFile.is_open()){
        std::cout << "file open error" << std::endl;
        return 1;
    }
    std::string line, temp;
    BMS song;
    while(std::getline(bmsFile, line)){
        size_t find_title = line.find("#TITLE ");
        size_t find_bpm = line.find("#BPM");
        size_t find_chart = line.find(":");
        if(find_title != std::string::npos){ // タイトルが見つかった場合の動き
            song.title = parseTitle(line);
            std::cout << "TITLE: " << song.title << std::endl;
        }
        if(find_bpm != std::string::npos){ // BPMが見つかったときの動き
            song.bpm = parseBPM(line);
            std::cout << "BPM: " << song.bpm << std::endl;
        }
        if(find_chart != std::string::npos){ // 譜面が見つかったときの動き
            parseChart(line, song.notes);
        }
    }
    for(const auto &note : song.notes){
        std::cout << "measure: " << note.measure << ", lane: " << note.lane << ", timing: " << note.timing << std::endl;
    }
    return 0;
}