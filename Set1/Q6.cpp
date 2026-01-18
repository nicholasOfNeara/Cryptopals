#include "../utils/utils.hpp"

int main() {
    std::ifstream file("Set1/inputs/Q6.txt");
    if (!file) {
        throw std::runtime_error("Failed to open file");
    }

    std::ostringstream ss;
    ss << file.rdbuf();   // reads entire file, including newlines
    std::string encryptedText =  ss.str();

    size_t nKeySizes = 40;

    std::vector<std::pair<uint8_t, double>> keySizeScores;
    keySizeScores.reserve(nKeySizes);

    std::vector<uint8_t> encryptedBytes = base64ToBytes(encryptedText);
    uint32_t nEncryptedBytes = encryptedBytes.size();

    for (size_t keySize = 2; keySize <= nKeySizes; keySize++) {
        double dist = 0;
        for (uint32_t i = 0; i < 5; i++) {
            std::vector<uint8_t> aBytes(&encryptedBytes[2*i*keySize], &encryptedBytes[(2*i + 1) * keySize]);
            std::vector<uint8_t> bBytes(&encryptedBytes[(2*i + 1) * keySize], &encryptedBytes[(2 * (i + 1)) * keySize]);
            dist += hammingDistanceBytes(aBytes, bBytes);
        }
        keySizeScores.push_back(std::make_pair(keySize, dist / keySize));
    }

    sortPairsAscending(keySizeScores);

    size_t nKeysToTry = 5;

    std::vector<std::string> decryptions;
    decryptions.reserve(nKeysToTry);

    for (size_t i = 0; i < nKeysToTry; i++) {
        decryptions.push_back(solveRepeatingKeyXor(encryptedBytes, keySizeScores[i].first));
    }

    auto rankedDecryptions = rankPlainText(decryptions);

    std::cout << rankedDecryptions[0].first << std::endl;
}

