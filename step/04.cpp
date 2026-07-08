#include <iostream>

//指定値と基準の差分を返す
int judge(int diff){
    return std::abs(diff);
}

int main(){
    int time, diff;
    std::cout << "Input time(target: 1000): ";
    std::cin >> time;

    diff = 1000 - time;

    if(judge(diff) <= 20){
        std::cout << "PG" << std::endl;
    } else {
        std::cout << "UNDER_G" << std::endl;
    }
    return 0;
}