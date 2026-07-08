#include <iostream>

//BPMが200以上だったらFAST、でなければNORMALと出力する(AIの思想が強い)
int main(){
    int bpm;
    std::cout << "Input BPM: ";
    std::cin >> bpm;

    if(bpm >= 200){
        std::cout << "FAST BPM" << std::endl;
    } else {
        std::cout << "NORMAL BPM" << std::endl;
    }

    return 0;
}