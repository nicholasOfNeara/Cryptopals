#include "../utils/utils.hpp"

#include <string>
#include <iostream>

int main() {
    std::string input = "49276d206b696c6c696e6720796f757220627261696e206c696b65206120706f69736f6e6f7573206d757368726f6f6d";
    std::string expected = "SSdtIGtpbGxpbmcgeW91ciBicmFpbiBsaWtlIGEgcG9pc29ub3VzIG11c2hyb29t";
    
    std::string ans = hexToBase64(input);

    std::cout << "ans: " << ans << std::endl;
    std::cout << "expected: " << expected << std::endl;
    std::cout << "matches: " << (ans == expected) << std::endl;

}