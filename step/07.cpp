#include <iostream>
#include <string>

int main(){
    std::string line = "#TITLE Test";
    std::string key = "#TITLE ";

    size_t pos = line.find("#TITLE");
    if(pos != std::string::npos){
        std::string title = line.substr(key.length());
        std::cout << "TITLE: " << title << std::endl;
    }

    return 0;
}