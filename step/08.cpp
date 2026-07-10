#include <iostream>
#include <string>

int main(){
    std::string notes = "0100010001000100";
    std::string temp;
    
    for(int i = 0; i < notes.length(); i += 2){
        temp = notes.substr(i, 2);
        if(temp == "01"){
            std::cout << "Note at " << i / 2 << std::endl;
        }
    }

    return 0;
}