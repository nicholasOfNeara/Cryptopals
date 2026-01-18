#include "../utils/utils.hpp"

int main() {
    std::string base64Input = readFileToString("Set1/inputs/Q7.txt");
    std::vector<uint8_t> encryptedBytes = base64ToBytes(base64Input);

    std::string inputKey = "YELLOW SUBMARINE";
    std::vector<uint8_t> keyBytes(inputKey.begin(), inputKey.end());

    std::vector<uint8_t> plainBytes = aes128EcbDecrypt(encryptedBytes, keyBytes);

    std::string ans(plainBytes.begin(), plainBytes.end());

    std::cout << ans << std::endl;

    return 0;
}