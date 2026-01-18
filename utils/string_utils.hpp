#pragma once

#include "includes.hpp"
#include "byte_utils.hpp"

const char base64Table[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";
    
uint8_t base64CharToByte(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    throw std::runtime_error("Invalid char");  // whitespace, newline, padding '=', invalid
}

const char hexTable[] = "0123456789abcdef";

uint8_t hexCharToNibble(char c) {
    if ('0' <= c && c <= '9') return c - '0';
    if ('a' <= c && c <= 'f') return c - 'a' + 10;
    if ('A' <= c && c <= 'F') return c - 'A' + 10;
    throw std::runtime_error("invalid hex");
}

uint8_t hexPairToByte(char high, char low) {
    return (hexCharToNibble(high) << 4) | hexCharToNibble(low);
}

std::vector<uint8_t> hexStrToBytes(std::string s) {
    int length = s.length();
    bool pad = length % 2;

    size_t fullBytes = length / 2;
    size_t totalBytes = fullBytes + pad;

    std::vector<uint8_t> bytes;
    bytes.reserve(totalBytes);

    for (size_t i = 0; i < fullBytes; i++) {
        bytes.push_back(hexPairToByte(s[2*i], s[2*i + 1]));
    }
    if (pad) {
        bytes.push_back(hexPairToByte('0', s[length-1]));
    }

    return bytes;
}


char sixBitstoBase64Char(uint8_t sixBits) {
    if (sixBits > 63) throw std::runtime_error("byte has more than 6 bits");
    return base64Table[sixBits];
}

std::string bytesToBase64(std::vector<uint8_t> bytes) {
    std::string out;
    size_t length = bytes.size();
    size_t nChars = ((length + 2) / 3 ) * 4;
    out.reserve(nChars);

    

    uint32_t buffer = 0;
    size_t bitsBuffered = 0;

    auto clearBuffer = [&buffer, &bitsBuffered, &out]() {
        while (bitsBuffered >= 6) {
            out += sixBitstoBase64Char(popMSB(buffer, bitsBuffered, 6));
        }
    };

    for (uint8_t byte : bytes) {
        buffer <<= 8;
        buffer += byte;
        bitsBuffered += 8;
        clearBuffer();
    }

    while (bitsBuffered > 0) {
        buffer <<= 8;
        bitsBuffered += 8; 
        clearBuffer();
    }

    return out;
}

std::string hexToBase64(std::string s) {
    std::vector<uint8_t> bytes = hexStrToBytes(s);
    return bytesToBase64(bytes);
}

std::string byteToHexStr(uint8_t byte) {
    std::string out;
    out.reserve(2);

    char high = hexTable[byte >> 4];
    char low = hexTable[byte % 16];

    out += high;
    out += low;

    return out;
}

std::string bytesToHexStr(std::vector<uint8_t> bytes) {
    std::string out;
    out.reserve(bytes.size() * 2);

    for (uint8_t byte : bytes) {
        out += byteToHexStr(byte);
    }

    return out;
}

std::vector<uint8_t> base64ToBytes(std::string base64String) {
    size_t nBufferedBits = 0;
    uint32_t buffer = 0;
    std::vector<uint8_t> out;
    out.reserve((base64String.size() * 6  + 7) / 8);

    auto clearBuffer = [&nBufferedBits, &buffer, &out] () {
        while (nBufferedBits >= 8) {
            uint8_t byte = popMSB(buffer, nBufferedBits, 8);
            out.push_back(byte);
        }
    };

    for (const char c : base64String) {
        if(c == '\n') continue;
        if(c == '=') break;
        buffer <<= 6;
        buffer += base64CharToByte(c);
        nBufferedBits += 6;
        clearBuffer();
    }

    return out;
}


uint32_t strHammingDistance(std::string a, std::string b) {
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