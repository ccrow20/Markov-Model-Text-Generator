#pragma once

#include <string>
#include <map>
#include <ctime>

class RandWriter {
 public:
    RandWriter(const std::string& str, size_t k);

    size_t orderK() const;

    int freq(const std::string& kgram) const;

    int freq(const std::string& kgram, char c) const;
    char kRand(const std::string& kgram);
    std::string generate(const std::string& kgram, size_t l);

 private:
    int k_;
    std::string word;
    std::map<std::string, std::map<char, int>> model;
};
