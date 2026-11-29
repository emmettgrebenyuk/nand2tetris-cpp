#include <fstream>
#include <iostream>
#include <string>
#include "../../src/assembler/parser.h"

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
    ofstream outFile("./tests/assembler/parser_output0.hack");

    if(!outFile.is_open()) {
        cerr << "Failed to open output file." << endl;
        return 1;
    }

    Parser my_parser(inFile);

    int step = 1;
    while(my_parser.hasMoreInstructions()) {
        my_parser.advance();
        outFile << "Step " << step << ": " << endl;
        my_parser.printParser(outFile);
        step++;
    }

    inFile.close();
    outFile.close();
}