#pragma once

#include <fstream>
#include <iostream>
#include <string>
#include "symbolTable.h"

namespace Assembler {
  // all possible instruction types
  enum class InstType {
    A_INST,  // A instruction   @17
    C_INST,  // C instruction   D=A+1
  };

  std::ostream& operator<<(std::ostream& os, InstType type);

  // all the information about an instruction.
  struct Instruction {
    InstType type;
    std::string symbol;
    std::string dest;
    std::string comp;
    std::string jump;
  };

  // print an entire instruction, including empty fields
  // e.g. print "dest: " for an a-instruction
  void printInstFull(Instruction inst, std::ostream& outStream);

  // print only non-empty fields for an instruction
  // e.g. only print type and field for an a instruction
  void printInstPartial(Instruction inst, std::ostream& outStream);

  // the purpose of the parser is to separate the
  // different parts of the instructions and put them
  // into a Instruction object to be translated into
  // machine code.
  class Parser {
    public:
      Parser(std::istream& inFile, SymbolTable& symbols);

      void printParser(std::ostream& outStream) const;
      bool hasMoreInstructions() const;
      void advance();
      Instruction getCurrentInst();
      int lineNum;

    private:
      std::istream& inFile;
      SymbolTable& symbols;
      Instruction currentInst;
      std::string nextLine;
      std::string cleanLine(std::string line);
      Instruction lineToInst(std::string line, int lineNum);
  };
};