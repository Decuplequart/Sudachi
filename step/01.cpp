#include <iostream>
#include <string>

//タイトル、BPM、TOTALを表示するだけ
int main(){
    std::string songTitle = "test";
    int bpm = 321;
    int total = 1000;

    std::cout << "SongTitle: " << songTitle << std::endl;
    std::cout << "BPM: " << bpm << std::endl;
    std::cout << "TOTAL: " << total << std::endl;
    
    return 0;
}