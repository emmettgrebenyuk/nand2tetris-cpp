#include <string>
#include <unordered_map>
#include <ostream>
#include "symbolTable.h"

namespace Assembler {
    SymbolTable::SymbolTable() :
        symbolTable{
            {"SP",      "0"},
            {"LCL",     "1"},
            {"ARG",     "2"},
            {"THIS",    "3"},
            {"THAT",    "4"},
            {"R0",      "0"},
            {"R1",      "1"},
            {"R2",      "2"},
            {"R3",      "3"},
            {"R4",      "4"},
            {"R5",      "5"},
            {"R6",      "6"},
            {"R7",      "7"},
            {"R8",      "8"},
            {"R9",      "9"},
            {"R10",     "10"},
            {"R11",     "11"},
            {"R12",     "12"},
            {"R13",     "13"},
            {"R14",     "14"},
            {"R15",     "15"},
            {"SCREEN",   "16384"},
            {"KBD",     "24576"}
        }
        {
        currentVarAddress = 16;
    }
    
    // this is used when the parser sees @var or @LOOP or @R1,
    // an A_INST without a number after "@"
    // if it is a new variable, it is assigned to the next
    // available memory address, and the current address is incremented
    // if the symbol already exists (@LOOP or @R1), do nothing
    void SymbolTable::addVar(std::string var) {
        if(!symbolTable.contains(var)) {
            symbolTable[var] = std::to_string(currentVarAddress);
            currentVarAddress++;
        }
    }
    
    // this is used in the first loop in main to add labels
    // e.g. (LOOP)
    void SymbolTable::addLabel(std::string label, int lineNum) {
        symbolTable[label] = std::to_string(lineNum);
    }

    // returns the "number" associated with the symbol
    std::string SymbolTable::getNum(std::string symbol) {
        return symbolTable.at(symbol);
    }

    void SymbolTable::printSymbolTable(std::ostream& outStream) {
        for(const auto& [symbol, num] : symbolTable) {
            outStream << "Symbol: " << symbol << std::endl;
        }
    }
}