#include <iostream>
#include <fstream>
#include <string>

// all possible instruction types
enum class InstType {
    A_INST,    // A instruction, like @17
    C_INST     // C instruction, like D=A+1
};

// all the information about an instruction.
struct Instruction {
    InstType type;
    std::string symbol;
    std::string dest;
    std::string comp;
    std::string jump;
};

// print out an instruction
void printInstruction(Instruction inst) {
    cout << "Type: " << inst.type << endl;
    cout << "Symbol: " << inst.symbol << endl;
    cout << "Dest: " << inst.dest << endl;
    cout << "Comp: " << inst.comp << endl;
    cout << "Jump: " << inst.jump << endl << endl;
}

// the purpose of the parser is to separate the
// different parts of the instructions and put them
// into a Instruction object to be translated into
// machine code.
class Parser {
    public:
    Parser(const std::istream& inFile);

    bool hasMoreInstructions();
    void advance();
    Instruction getCurrentInst();

    private:

    std::istream inFile;
    Instruction currentInst;
    string nextLine;
}