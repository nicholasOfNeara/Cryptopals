#include "../utils/utils.hpp"

int main() {
    std::string input = "1b37373331363f78151b7f2b783431333d78397828372d363c78373e783a393b3736";
    std::vector<uint8_t> bytes = hexStrToBytes(input);
    auto decryptions = rankDecryptions(bytes);
    std::string bestDecrypt = decryptions[0].first;

    std::cout << bestDecrypt << std::endl;
}