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
    ifstream inFile("./tests/assembler/asm_input1.asm");

    if(!inFile.is_open()) {
        cerr << "Failed to open input file." << endl;
        return 1;
    }

    // open the output file stream
    ofstream outFile("./tests/assembler/parser_output1.txt");

    if(!outFile.is_open()) {
        cerr << "Failed to open output file." << endl;
        return 1;
    }
    
    SymbolTable symbols = SymbolTable();

    Parser my_parser(inFile, symbols);
    
    int currentROMAddress = 0;
    string line;
    while (getline(inFile, line)) {
        // remove all spaces from the line
        erase_if(line, [](unsigned char c) {return std::isspace(c);});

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