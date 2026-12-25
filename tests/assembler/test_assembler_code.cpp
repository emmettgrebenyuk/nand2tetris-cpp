#include <fstream>
#include <iostream>
#include <string>
#include "../../src/assembler/parser.h"
#include "../../src/assembler/code.h"
#include "../../src/assembler/symbolTable.h"

using namespace std;
using namespace Assembler;

int main() {
    // open the input file stream
    ifstream inFile("./tests/assembler/asm_input_labels.asm");

    if(!inFile.is_open()) {
        cerr << "Failed to open input file." << endl;
        return 1;
    }

    // open the output file stream
    ofstream outFile("./tests/assembler/code_output_labels.hack");

    if(!outFile.is_open()) {
        cerr << "Failed to open output file." << endl;
        return 1;
    }

    SymbolTable symbols = SymbolTable();
    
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

    Parser my_parser(inFile, symbols);

    int step = 1;
    while(my_parser.hasMoreInstructions()) {
        my_parser.advance();

        Instruction currentInst = my_parser.getCurrentInst();
        
        string translatedInst = translateInst(currentInst);

        outFile << "Step " << step << ":" << endl;
        outFile << translatedInst << endl << endl;
        step++;
    }

    inFile.close();
    outFile.close();
}