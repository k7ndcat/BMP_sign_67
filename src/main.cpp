#include "arguments.h"
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {
void printUsage(std::ostream& out) {
    out << "Usage: bmp_sign INPUT.bmp OUTPUT.bmp [POSITION]\n"
        << "Positions: top-left, top-right, bottom-left, bottom-right (default)\n";
}
}

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string_view(argv[1]) == "--help") {
        printUsage(std::cout);
        return 0;
    }
    try {
        const Arguments arguments = parseArguments(argc, argv);
        validatePaths(arguments);
        std::cout << "Arguments and paths are valid.\n"
                  << "Input: " << arguments.input.string() << '\n'
                  << "Output: " << arguments.output.string() << '\n'
                  << "Position: " << positionName(arguments.position) << '\n'
                  << "BMP processing is not connected yet; no output file was created.\n";
        return 0;
    } catch (const std::invalid_argument& error) {
        std::cerr << "Argument error: " << error.what() << '\n';
        printUsage(std::cerr);
        return 2;
    } catch (const std::exception& error) {
        std::cerr << "Path error: " << error.what() << '\n';
        return 1;
    }
}
