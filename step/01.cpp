#include <iostream>
#include <string>

//タイトル、BPM、TOTALを表示するだけ
int main(){
    std::string songtitle = "test";
    int bpm = 321;
    int total = 1000;

    std::cout << "SongTitle: " << songtitle << std::endl;
    std::cout << "BPM: " << bpm << std::endl;
    std::cout << "TOTAL: " << total << std::endl;
    
    return 0;
}