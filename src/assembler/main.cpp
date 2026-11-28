#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include "parser.h"
#include "code.h"

using namespace std;

int main() {
    // ask the user for the input file name

    // open the input file stream

    // open the output file stream

    Parser parser(inputFile);

    // loop through every instruction. for every instruction:
    // - get the Instruction object from the parser
    // - hand it off to get translated to machine code
    // - write the machine instruction to the output file
    while (parser.hasMoreInstructions()) {
        parser.advance();
        currentInst = parser.getCurrentInst();


    }

}