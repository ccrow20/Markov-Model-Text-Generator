#include <iostream>
#include <string>
#include "RandWriter.hpp"

RandWriter::RandWriter(const std::string& str, size_t k) : k_(k), word(str) {
    if (k > str.length()) {
        throw std::logic_error("k cannot be greater than the text");
    }
    size_t n = str.size();
    std::string text = str + str.substr(0, k);

    for (size_t i = 0; i < n; ++i) {
        std::string kgram = text.substr(i, k);
        char nextChar = text[i + k];
        model[kgram][nextChar]++;
    }
}

size_t RandWriter::orderK() const {
    return k_;
}

int RandWriter::freq(const std::string& kgram) const {
    if (static_cast<int>(kgram.length()) != k_) {
        throw std::logic_error("Invalid kgram length");
    }

    int total;
    auto it = model.find(kgram);
    if (it == model.end())
        return 0;

    total = 0;
    for (const auto& pair : it->second) {
        total += pair.second;
    }
    return total;
}

int RandWriter::freq(const std::string& kgram, char c) const {
    if (static_cast<int>(kgram.length()) != k_) {
        throw std::logic_error("Invalid kgram length");
    }
    if (model.find(kgram) == model.end()) {
        throw std::logic_error("Unknown kgram");
    }

    auto it = model.find(kgram);
    if (it == model.end())
        return 0;

    auto it2 = it->second.find(c);
    if (it2 == it->second.end())
        return 0;

    return it2->second;
}

char RandWriter::kRand(const std::string& kgram) {
    int total;
    auto it = model.find(kgram);
    const auto& freqMap = it->second;

    total = 0;
    for (const auto& p : freqMap) {
        total += p.second;
    }

    int r = std::rand() % total + 1;

    for (const auto& p : freqMap) {
        r -= p.second;
        if (r <= 0)
            return p.first;
    }

    throw std::logic_error("w");
}

std::string RandWriter::generate(const std::string& kgram, size_t l) {
    std::string result = kgram;
    while (result.length() < static_cast<size_t>(l)) {
        std::string lastKgram = result.substr(result.length() - k_, k_);
        result += kRand(lastKgram);
    }
    return result;
}


