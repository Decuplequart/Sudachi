#include <iostream>
#include <string>

int main(){
    std::string notes = "0100010001000100";
    std::string temp;
    int totalTime = 4000;
    int measure = totalTime / (notes.length() / 2);

    for(int i = 0; i < notes.length(); i += 2){
        temp = notes.substr(i, 2);
        if(temp == "01"){
            std::cout << i / 2 * measure << "ms" << std::endl;
        }
    }

    return 0;
}
