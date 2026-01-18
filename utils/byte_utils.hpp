#pragma once

#include "includes.hpp"

uint32_t popMSB(uint32_t& buffer, size_t& bitsBuffered, size_t n) {
    if (n > bitsBuffered) throw std::runtime_error("too few bits in buffer");
    
    uint32_t msb = buffer >> (bitsBuffered - n);
    buffer -= msb << (bitsBuffered - n);
    bitsBuffered -= n;

    return msb;
}

uint32_t getMSB(uint32_t& buffer, size_t& bitsBuffered, size_t n) {
    if (n > bitsBuffered) throw std::runtime_error("too few bits in buffer");
    return buffer >> (bitsBuffered - n);
}

std::vector<uint8_t> XORByteSequences(std::vector<uint8_t> A, std::vector<uint8_t> B) {
    if (A.size() != B.size()) throw std::runtime_error("byte sequences have unequal length");
    std::vector<uint8_t> out;
    out.reserve(A.size());

    for (size_t i = 0; i < A.size(); i++) {
        out.push_back(A[i] ^ B[i]);
    }

    return out;
}

std::vector<uint8_t> XORBytesAgainstByte(std::vector<uint8_t> bytes, uint8_t key) {
    std::vector<uint8_t> out;
    out.reserve(bytes.size());

    for (const uint8_t& byte : bytes) {
        out.push_back(byte ^ key);
    }

    return out;
}

std::vector<uint8_t> XORBytesAgainstBytes(std::vector<uint8_t> textBytes, std::vector<uint8_t> keyBytes) {
    std::vector<uint8_t> outBytes;
    outBytes.reserve(textBytes.size());

    size_t nKeyBytes = keyBytes.size();
    size_t keyByteIdx = 0;
    for (const uint8_t textByte : textBytes) {
        uint8_t keyByte = keyBytes[keyByteIdx];
        outBytes.push_back(textByte ^ keyByte);
        keyByteIdx += 1;
        keyByteIdx %= nKeyBytes;
    }

    return outBytes;
}

uint8_t hammingDistance(uint8_t a, uint8_t b) {
    uint8_t out = 0;

    for (size_t i = 0; i < 8; i++) {
        if ((a % 2) != (b % 2)) {
            out++;
        }
        a >>= 1;
        b >>= 1;
    }

    return out;
}

uint32_t hammingDistanceBytes(std::vector<uint8_t> a, std::vector<uint8_t> b) {
    uint32_t aBytes = a.size();
    uint32_t bBytes = b.size();

    uint32_t nBytes = std::max(aBytes, bBytes);
    uint32_t ans = 0;

    for (uint32_t i = 0; i < nBytes; i++) {
        uint8_t aByte;
        uint8_t bByte;

        if (i < aBytes) {
            aByte = a[i];
        }
        else {
            aByte = 0;
        }

        if (i < bBytes) {
            bByte = b[i];
        }
        else {
            bByte = 0;
        }

        ans += hammingDistance(aByte, bByte);
    }

    return ans;
}