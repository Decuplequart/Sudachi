#include <iostream>
#include <string>
#include <vector>

int main(){
    std::string channel = "11";
    int chNumber = std::stoi(channel);
    if(chNumber >= 10 && chNumber < 20){
        int lane = chNumber - 10;
        std::cout << "lane: " << lane << std::endl;
    }

    return 0;
}