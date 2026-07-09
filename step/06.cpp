#include <iostream>
#include <vector>

struct Note{
    int lane;
    int timing;
};

int main(){
    std::vector<Note> notes;
    int x  = 1, y = 1000;
    for(int i = 0; i < 4; i++){
        notes.push_back({x, y});
        x += 1;
        y += 500;
    }

    for(const auto& note : notes){
        std::cout << "lane: " << note.lane << ", timing: " << note.timing << std::endl;
    }
    return 0;
}