#include <iostream>
#include "BmsParser.h"

int main() {
    BmsParser parser;

    if (!parser.load("test.bms")) {
        std::cout << "Failed to load file\n";
        return 1;
    }

    parser.calculateTiming();

    parser.printNotes();

    return 0;
}
