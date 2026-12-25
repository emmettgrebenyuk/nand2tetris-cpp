#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include "code.h"
#include "symbolTable.h"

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

    SymbolTable symbols = SymbolTable();

    // LOOP 1
    // identify all the labels and put them into the symbol
    // table
    int currentROMAddress = 0;
    string line;
    while (getline(inFile, line)) {
        size_t commentI = line.find("//");
        string cleanLine = (commentI == string::npos) ? line : line.substr(0, commentI);

        erase_if(cleanLine, [](unsigned char c) {return isspace(c);});

        if(cleanLine.empty()) {
            continue;
        }

        // if the line is a label, get the name and add it
        // to the symbol table
        if(line.front() == '(') {
            string labelName = line.substr(1, line.find(")")-1);
            symbols.addLabel(labelName, currentROMAddress);
        }
        // increment the current rom address if this was
        // a real instruction, not a comment or empty line
        else if(line.front() != '/' && !line.empty()) {
            currentROMAddress++;
        }
    }

    inFile.clear();
    inFile.seekg(0, ios::beg);
    
    Parser parser(inFile, symbols);

    // LOOP 2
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