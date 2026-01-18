#include "../utils/utils.hpp"

int main() {
    std::ifstream file("Set1/inputs/Q4.txt");
    if (!file) {
        std::cerr << "Failed to open file\n";
        return 1;
    }

    double currBestScore = 0;
    std::string currBest;

    std::string line;
    while (std::getline(file, line)) {
        std::vector<uint8_t> bytes = hexStrToBytes(line);
        auto decryptions = rankDecryptions(bytes);

        auto [bestString, bestScore] = decryptions[0];

        if (bestScore > currBestScore) {
            currBest = bestString;
            currBestScore = bestScore;
        }
    }

    std::cout << currBest << std::endl;

    return 0;
}