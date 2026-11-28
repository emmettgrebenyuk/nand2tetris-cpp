#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include "parser.h"

using namespace std;

Parser::Parser(const istrean& inFile) {
    advance();
}


bool Parser::hasMoreInstructions() {
    return !nextLine.is_empty();
}

// translate a raw line of text into an Instruction
// assume the line is clean, without spaces or comments
// "D=M-1" -> type, symbol, dest, comp, jump
// unused fields, like jump above, are left empty
Instruction lineToInst(string line) {
    Instruction returnInst;

    // first char is '@'
    // A_INST       type
    // after @      symbol
    if(line.front() == '@') {
        returnInst.type = InstType::A_INST;
        returnInst.symbol = line.substr(1);
    }

    // C_INST       type
    // AM=D-1;JEQ
    // D=A
    // 0;JMP
    // before =     dest
    // before ;     comp
    // after  ;     jump
    else {
        returnInst.type = InstType::C_INST;

        int equalI;
        equalI = line.find("=");
        // if there is a "="
        if(equalI != string::npos) {
            // dest is everything before the =
            returnInst.dest = line.substr(0, equalI);
            // chop off the dest so we can process the rest
            // of the line
            line = line.substr(equalI+1);
        }

        int semiColonI;
        semiColonI = line.find(";");
        // if there is a ";"
        if(semiColonI != string::npos) {
            // jump is everything after the ;
            returnInst.jump = line.substr(semiColonI+1);
            // chop off the jump so what remains ofline is
            // only comp
            line = line.substr(0, semiColonI);
        }
        // dest and jump have been removed already, so
        // line is just comp now
        returnInst.comp = line;
    }

    return returnInst;
}

// advance() fetches the next valid instruction and puts
// it in currentInst. nextInst is empty if currentInst
// is the last instruction.
void Parser::advance() {
    // translate nextLine into the current instruction.
    // assume nextLine is not empty.
    currentInst = lineToInst(nextLine);

    // fetch the next line. if it is empty, then main will
    // stop looping through the program.
    nextLine.clear();
    while(getline(inFile, nextLine)) {
        string goodLine = cleanLine(nextLine);
        if(!goodLine.is_empty()) {
            nextLine = goodLine;
            break;
        }
    }
}

// cleanLine(line) gets rid of spaces and comments
string Parser::cleanLine(string line) {
    int commentI = line.find("//");
    string cleanLine = (commentI == string::npos) ? line : substring(0, commentI);

    std::erase_if(cleanLine, [](unsigned char c) {return std::isspace(c)})

    return cleanLine;
}

Instruction Parser::getCurrentInst() {
    return currentInst;
}