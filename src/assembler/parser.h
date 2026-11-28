#include <fstream>
#include <iostream>
#include <string>

namespace Assembler {
  // all possible instruction types
  enum class InstType {
    A_INST,  // A instruction, like @17
    C_INST   // C instruction, like D=A+1
  };

  // all the information about an instruction.
  struct Instruction {
    InstType type;
    std::string symbol;
    std::string dest;
    std::string comp;
    std::string jump;
  };

  // the purpose of the parser is to separate the
  // different parts of the instructions and put them
  // into a Instruction object to be translated into
  // machine code.
  class Parser {
    public:
      Parser(std::istream& inFile);

      void printParser() const;
      bool hasMoreInstructions() const;
      void advance();
      Instruction getCurrentInst();

    private:
      std::istream& inFile;
      Instruction currentInst;
      std::string nextLine;
      std::string cleanLine(std::string line);
  };
};  // namespace Assembler