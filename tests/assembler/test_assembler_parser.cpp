#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include "../../src/assembler/parser.h"

using namespace std;
using namespace Assembler;

int main() {
    // open the input file stream
    ifstream inFile("test/parser_input0.txt");

    // open the output file stream
    ofstream outFile("test/parser_output0.txt");

    Parser my_parser(inFile);

    cout << "printParser(): " << endl;
    my_parser.printParser();
    cout << "end printParser()" << endl;
}