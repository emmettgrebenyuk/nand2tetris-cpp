#include <fstream>
#include <iostream>
#include <string>
#include "parser.h"

namespace Assembler {
    std::ostream& operator<<(std::ostream& os, InstType type) {
        switch(type) {
            case InstType::A_INST: return os << "A_INST";
            case InstType::C_INST: return os << "C_INST";
            default: return os << "UNKNOWN";
        }
    }

    // print an entire instruction, including empty fields
    // e.g. print "dest: null" for an a-instruction
    void printInstFull(Instruction inst, std::ostream& outStream) {
        outStream << "Type: " << inst.type << std::endl;
        outStream << "Symbol: " << inst.symbol << std::endl;
        outStream << "Dest: " << inst.dest << std::endl;
        outStream << "Comp: " << inst.comp << std::endl;
        outStream << "Jump: " << inst.jump << std::endl;
    }

    // print only non-empty fields for an instruction
    // e.g. only print type and field for an a instruction
    void printInstPartial(Instruction inst, std::ostream& outStream) {
        if(inst.type == InstType::A_INST) {
            outStream << "Type: " << inst.type << std::endl;
            outStream << "Symbol: " << inst.symbol << std::endl;
        } else {
            outStream << "Type: " << inst.type << std::endl;
            outStream << "Dest: " << inst.dest << std::endl;
            outStream << "Comp: " << inst.comp << std::endl;
            outStream << "Jump: " << inst.jump << std::endl;
        }
    }

    // the purpose of the parser is to separate the
    // different parts of the instructions and put them
    // into a Instruction object to be translated into
    // machine code.
    // the parser stores the current instruction to be
    // translated, and the next line to be turned into
    // an Instruction.
    Parser::Parser(std::istream& inF) : inFile(inF) {
        nextLine.clear();
        while(getline(inFile, nextLine)) {
            std::string goodLine = cleanLine(nextLine);
            if(!goodLine.empty()) {
                nextLine = goodLine;
                break;
            }
        }
        lineNum = -1;
    }

    void Parser::printParser(std::ostream& outStream) const {
        outStream << "hasMoreInstructions: " << hasMoreInstructions() << std::endl;
        outStream << "currentInst: " << std::endl;
        printInstPartial(currentInst, outStream);
        outStream << "nextLine: " << nextLine << std::endl << std::endl;
    }

    bool Parser::hasMoreInstructions() const {
        return !nextLine.empty();
    }

    // translate a raw line of text into an Instruction
    // assume the line is clean, without spaces or comments
    // "D=M-1" -> type, symbol, dest, comp, jump
    // unused fields, like jump above, are set to "null"
    Instruction lineToInst(std::string line, int lineNum) {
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

            size_t equalI;
            equalI = line.find("=");
            // if there is a "="
            if(equalI != std::string::npos) {
                // dest is everything before the =
                returnInst.dest = line.substr(0, equalI);
                // chop off the dest so we can process the rest
                // of the line
                line = line.substr(equalI+1);
            } else { // if there is no "=", then dest = null
                returnInst.dest = "null";
            }

            size_t semiColonI;
            semiColonI = line.find(";");
            // if there is a ";"
            if(semiColonI != std::string::npos) {
                // jump is everything after the ;
                returnInst.jump = line.substr(semiColonI+1);
                // chop off the jump so what remains ofline is
                // only comp
                line = line.substr(0, semiColonI);
            } else { // if there is no ";", then jump = null
                returnInst.jump = "null";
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
        lineNum++;
        // translate nextLine into the current instruction.
        // assume nextLine is not empty.
        currentInst = lineToInst(nextLine, lineNum);

        // fetch the next line. if it is empty, then main will
        // stop looping through the program.
        nextLine.clear();
        while(getline(inFile, nextLine)) {
            std::string goodLine = cleanLine(nextLine);
            if(!goodLine.empty()) {
                nextLine = goodLine;
                break;
            }
        }
    }

    // cleanLine(line) gets rid of spaces and comments
    std::string Parser::cleanLine(std::string line) {
        size_t commentI = line.find("//");
        std::string cleanLine = (commentI == std::string::npos) ? line : line.substr(0, commentI);

        std::erase_if(cleanLine, [](unsigned char c) {return std::isspace(c);});

        return cleanLine;
    }

    Instruction Parser::getCurrentInst() {
        return currentInst;
    }
}