#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include "code.h"

using namespace std;
using namespace Assembler;
namespace fs = filesystem;

int main() {
    // ask the user for the input file name
    cout << "Input file path: ";
    string inputFileName;
    cin >> inputFileName;

    // open the input file stream
    ifstream inFile(inputFileName);

    if(!inFile.is_open()) {
        cerr << "Failed to open input file." << endl;
        return 1;
    }

    size_t lastPeriod = inputFileName.rfind(".");
    string outFileName = inputFileName.substr(0, lastPeriod);
    // open the output file stream
    outFileName += ".hack";
    ofstream outFile(outFileName);

    if(!outFile.is_open()) {
        cerr << "Failed to open output file." << endl;
        return 1;
    }

    Parser parser(inFile);

    // loop through every instruction. for every instruction:
    // - get the Instruction object from the parser
    // - hand it off to get translated to machine code
    // - write the machine instruction to the output file
    while (parser.hasMoreInstructions()) {
        parser.advance();
        Instruction currentInst = parser.getCurrentInst();

        string translatedInst = translateInst(currentInst);

        outFile << translatedInst << endl;
    }
    inFile.close();
    outFile.close();
}