#include <fstream>
#include <iostream>
#include <string>
#include "../../src/assembler/code.h"

using namespace std;
using namespace Assembler;

int main() {
    // open the input file stream
    ifstream inFile("./tests/assembler/asm_input0.txt");

    if(!inFile.is_open()) {
        cerr << "Failed to open input file." << endl;
        return 1;
    }

    // open the output file stream
    ofstream outFile("./tests/assembler/binary_output0.hack");

    if(!outFile.is_open()) {
        cerr << "Failed to open output file." << endl;
        return 1;
    }

    Parser my_parser(inFile);

    while(my_parser.hasMoreInstructions()) {
        my_parser.advance();
        Instruction currentInst = my_parser.getCurrentInst();

        string translatedInst = translateInst(currentInst);

        outFile << translatedInst << endl;
    }

    inFile.close();
    outFile.close();
}