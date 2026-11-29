#pragma once

#include <string>
#include <unordered_map>

namespace Assembler {
    // the SymbolTable holds information about all the
    // symbols used in the program.
    class SymbolTable {
        public:
            SymbolTable();
            void addVar(std::string symbol);
            void addLabel(std::string symbol, int lineNum);
            std::string getNum(std::string symbol);
            void printSymbolTable(std::ostream& outStream);

        private:
            std::unordered_map<std::string, std::string> symbolTable;
            int currentVarAddress;
    };
}