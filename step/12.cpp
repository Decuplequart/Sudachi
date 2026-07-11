#include <iostream>
#include <string>
#include <vector>

int main(){
    std::string line = "#00111:01000100";
    std::string measure_str = line.substr(1, 3);
    int measure = std::stoi(measure_str);
    std::string channel_str = line.substr(4, 2);
    int channel = std::stoi(channel_str);
    size_t pos = line.find(':');
    std::string notes_str = line.substr(pos + 1);
    
    std::cout << "measure: " << measure << "\nchannel: " << channel << "\ndata: " << notes_str << std::endl;

    return 0;
}