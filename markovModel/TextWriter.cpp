#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "RandWriter.hpp"

int main(int argc, char* argv[]) {
    srand(time(0));

    if (argc != 3) {
        std::cerr << "Incorrect amount of arguments" << std::endl;
        return -1;
    }

    size_t k = std::stoi(argv[1]);
    size_t L = std::stoi(argv[2]);

    std::string inputText;
    std::getline(std::cin, inputText, '\0');

    RandWriter writer(inputText, k);

    std::string kgram = inputText.substr(0, k);
    std::string result = kgram;

    for (size_t i = 0; i < L - k; ++i) {
        char nextChar = writer.kRand(kgram);
        result += nextChar;
        kgram = kgram.substr(1) + nextChar;
    }

    std::cout << result << std::endl;

    return 0;
}
