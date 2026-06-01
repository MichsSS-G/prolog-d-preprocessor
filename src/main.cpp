#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Translator.hpp"

static std::string read_file(const std::string &path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Cannot open input file: " + path);
    }

    std::ostringstream buffer;
    buffer << input.rdbuf();
    return buffer.str();
}

static void write_file(const std::string &path, const std::string &content) {
    std::ofstream output(path);
    if (!output) {
        throw std::runtime_error("Cannot open output file: " + path);
    }

    output << content;
}

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: prolog_d_preprocessor <input.pld> <output.pl>\n";
        return 1;
    }

    try {
        const std::string inputPath = argv[1];
        const std::string outputPath = argv[2];

        const std::string source = read_file(inputPath);

        Translator translator;
        const std::string translated = translator.translate(source);

        write_file(outputPath, translated);

        std::cout << "Translation completed: " << outputPath << '\n';
    } catch (const std::exception &error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}