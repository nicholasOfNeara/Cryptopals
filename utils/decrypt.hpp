#pragma once

#include "includes.hpp"
#include "string_utils.hpp"
#include "byte_utils.hpp"
#include "sort_utils.hpp"

const double HIGHFREQ_CHAR = 5;
const double MIDFREQ_CHAR = 2;



std::unordered_map<char, double> FREQ_SCORE_MAP = {
    {'e', HIGHFREQ_CHAR},
    {'s', HIGHFREQ_CHAR},
    {' ', HIGHFREQ_CHAR},
    {'t', MIDFREQ_CHAR},
    {'a', MIDFREQ_CHAR},
    {'i', MIDFREQ_CHAR},
    {'o', MIDFREQ_CHAR},
    {'u', MIDFREQ_CHAR}
};

std::string XORHexStrAgaianstChar(std::string hexStr, char c) {
    std::vector<uint8_t> bytes = hexStrToBytes(hexStr);
    std::vector<uint8_t> decryptedBytes = XORBytesAgainstByte(bytes, c);

    std::string ascii_str(decryptedBytes.begin(), decryptedBytes.end());

    return ascii_str;
}

std::string XORAsciiAgainstAsciiStr(std::string text, std::string key) {
    std::vector<uint8_t> keyBytes(key.begin(), key.end());
    std::vector<uint8_t> textBytes(text.begin(), text.end());
    
    std::vector<uint8_t> XORBytes = XORBytesAgainstBytes(textBytes, keyBytes);

    return bytesToHexStr(XORBytes);
}

double scorePlainText(std::string text) {
    double score = 0;
    int n = text.length();
    
    for (char c : text) {
        if (FREQ_SCORE_MAP.find(tolower(c)) != FREQ_SCORE_MAP.end()) {
            score += FREQ_SCORE_MAP[tolower(c)];
        }
    }

    return score / n;
}

std::vector<std::pair<std::string, double>> rankPlainText(std::vector<std::string> texts) {
    std::vector<std::pair<std::string, double>> scoredStrings;
    scoredStrings.reserve(texts.size());

    for (const std::string& text : texts) {
        scoredStrings.push_back(std::make_pair(text, scorePlainText(text)));
    }

    sortPairsDescending(scoredStrings);
    return scoredStrings;
}

std::vector<std::pair<std::string, double>> rankDecryptions(std::vector<uint8_t> bytes) {
    std::vector<std::pair<std::string, double>> scoredStrings;
    scoredStrings.reserve(256);

    for (uint8_t i = 0; i < 255; i++) {
        std::vector<uint8_t> XORBytes = XORBytesAgainstByte(bytes, i);
        std::string descryptedString(XORBytes.begin(), XORBytes.end());
        scoredStrings.push_back(std::make_pair(descryptedString, scorePlainText(descryptedString)));
    }

    sortPairsDescending(scoredStrings);

    return scoredStrings;
}

std::string solveRepeatingKeyXor(std::vector<uint8_t> encryptedBytes, size_t keySize) {
    std::vector<uint8_t> decryptedBytes(encryptedBytes.size());

    uint32_t blockLength = (encryptedBytes.size() + keySize - 1) / keySize;

    for (size_t offset = 0; offset < keySize; offset++) {
        std::vector<uint8_t> modBlock;
        modBlock.reserve(blockLength);
        uint32_t byteIdx = offset;
        while (byteIdx < encryptedBytes.size()) {
            modBlock.push_back(encryptedBytes[byteIdx]);
            byteIdx += keySize;
        }

        std::string bestStr = rankDecryptions(modBlock)[0].first;

        byteIdx = offset;
        while (byteIdx < encryptedBytes.size()) {
            decryptedBytes[byteIdx] = bestStr[byteIdx / keySize];
            byteIdx += keySize;
        }
    }

    std::string outStr(decryptedBytes.begin(), decryptedBytes.end());
    return outStr;
}

