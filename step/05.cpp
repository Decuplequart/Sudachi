#include <iostream>

struct Note{
    int lane;
    int time;
};

int main(){
    Note n1;
    n1.lane = 3;
    n1.time = 1500;
    
    std::cout << "lane: " << n1.lane << ", time: " << n1.time << std::endl;

    return 0;
}