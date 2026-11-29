#include <string>
#include <bitset>
#include <unordered_map>
#include "code.h"

// The purpose of this file is to take in an Instruction
// object and convert it to a machine instruction.
namespace Assembler {
    // i have included any order of dest, like DM vs MD
    inline const std::unordered_map<std::string, std::string> destTable = {
        {"null",    "000"},
        {"M",       "001"},
        {"D",       "010"},
        {"MD",      "011"},
        {"DM",      "011"},
        {"A",       "100"},
        {"AM",      "101"},
        {"MA",      "101"},
        {"AD",      "110"},
        {"DA",      "110"},
        {"AMD",     "111"},
        {"ADM",     "111"},
        {"MAD",     "111"},
        {"MDA",     "111"},
        {"DMA",     "111"},
        {"DAM",     "111"}
    };

    inline const std::unordered_map<std::string, std::string> jumpTable = {
        {"null",    "000"},
        {"JGT",     "001"},
        {"JEQ",     "010"},
        {"JGE",     "011"},
        {"JLT",     "100"},
        {"JNE",     "101"},
        {"JLE",     "110"},
        {"JMP",     "111"}
    };

    // includes 'a' that precedes 'cccccc'
    inline const std::unordered_map<std::string, std::string> compTable = {
        {"0",       "0101010"},
        {"1",       "0111111"},
        {"-1",      "0111010"},
        {"D",       "0001100"},
        {"A",       "0110000"},
        {"M",       "1110000"},
        {"!D",      "0001100"},
        {"!A",      "0110001"},
        {"!M",      "1110001"},
        {"-D",      "0001111"},
        {"-A",      "0110011"},
        {"-M",      "1110011"},
        {"D+1",     "0011111"},
        {"A+1",     "0110111"},
        {"M+1",     "1110111"},
        {"D-1",     "0001110"},
        {"A-1",     "0110010"},
        {"M-1",     "1110010"},
        {"D+A",     "0000010"},
        {"D+M",     "1000010"},
        {"D-A",     "0010011"},
        {"D-M",     "1010011"},
        {"A-D",     "0000111"},
        {"M-D",     "1000111"},
        {"D&A",     "0000000"},
        {"D&M",     "1000000"},
        {"D|A",     "0010101"},
        {"D|M",     "1010101"}
    };

    // function used to translate a single instruction.
    // passes off the instruction based on its type.
    std::string translateInst(const Instruction& inst) {
        switch(inst.type) {
            case InstType::A_INST: return translateAInst(inst);
            case InstType::C_INST: return translateCInst(inst);
            default: return "ERROR";
        }
    }

    // translate an A instruction
    // e.g.
    // @15 -> 0000 0000 0000 1111
    std::string translateAInst(const Instruction& inst) {
        return std::bitset<16>(std::stoi(inst.symbol)).to_string();
    }

    // translate a C instruction
    // e.g.
    // D=M-1;JLT -> 1111  1100 1001 0100
    // 111a cccc ccdd djjj
    std::string translateCInst(const Instruction& inst) {
        std::string translatedInst;
        translatedInst += "111";
        translatedInst += compTable.at(inst.comp);
        translatedInst += destTable.at(inst.dest);
        translatedInst += jumpTable.at(inst.jump);
        return translatedInst;
    }
}