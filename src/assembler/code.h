#pragma once

#include <string>
#include <bitset>
#include <unordered_map>
#include "parser.h"

namespace Assembler {
    std::string translateInst(const Instruction& inst);

    std::string translateAInst(const Instruction& inst);

    std::string translateCInst(const Instruction& inst);
}