#include "../utils/utils.hpp"

#include <string>
#include <iostream>
#include <vector>

int main() {
    std::string input1 = "1c0111001f010100061a024b53535009181c";
    std::string input2 = "686974207468652062756c6c277320657965";
    std::string expected = "746865206b696420646f6e277420706c6179";

    std::vector<uint8_t> bytes1 = hexStrToBytes(input1);
    std::vector<uint8_t> bytes2 = hexStrToBytes(input2);
    std::vector<uint8_t> ansBytes = XORByteSequences(bytes1, bytes2);
    std::string ans = bytesToHexStr(ansBytes);

    std::cout << "matches: " << (expected == ans) << std::endl;
}