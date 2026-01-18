#include "../utils/utils.hpp"

double pctUniqueBytes(std::vector<std::uint8_t> bytes) {
    if (bytes.empty()) {
        throw std::runtime_error("no bytes");
    }
    std::unordered_map<uint8_t, double> seenBytes;
    size_t nUniqueBytes = 0;

    for (const uint8_t& byte : bytes) {
        if (seenBytes.find(byte) == seenBytes.end()) {
            seenBytes[byte] = 0;
            nUniqueBytes++;
        }
    }

    return static_cast<double>(nUniqueBytes) / bytes.size();
}

int main() {
    std::vector<std::string> inputHexStrings = readFileToLines("Set1/inputs/Q8.txt");

    std::vector<std::pair<std::string, double>> scoredHex;
    scoredHex.reserve(inputHexStrings.size());

    std::vector<std::vector<uint8_t>> inputBytes;
    inputBytes.reserve(inputHexStrings.size());

    for (const std::string& hexStr : inputHexStrings) {
        inputBytes.push_back(hexStrToBytes(hexStr));
        scoredHex.push_back(std::make_pair(
            hexStr,
            pctUniqueBytes(hexStrToBytes(hexStr))
        ));
    }

    sortPairsAscending(scoredHex);

    std::cout << scoredHex[0].first << std::endl;

}