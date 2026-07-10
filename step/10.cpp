#include <iostream>
#include <string>
#include <vector>

struct Note{
    int lane;
    int timing;
};

int main(){
    std::vector<Note> notes;
    std::string notech = "0100010001000100";
    std::string temp;
    int totalTime = 4000;
    int objTime = totalTime / (notech.length() / 2);

    for(int i = 0; i < notech.length(); i += 2){
        temp = notech.substr(i, 2);
        if(temp == "01"){
            notes.push_back({1, i / 2 * objTime});
        }
    }

    for(const auto& note : notes){
        std::cout << "lane: " << note.lane << " timing: " << note.timing << "ms" << std::endl;
    }

    return 0;
}