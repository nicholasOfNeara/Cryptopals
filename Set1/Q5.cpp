#include "../utils/utils.hpp"

int main() {
    std::string inputText =
        "Burning 'em, if you ain't quick and nimble\n"
        "I go crazy when I hear a cymbal";
    ;
    std::string inputKey = "ICE";
    std::string expected = "0b3637272a2b2e63622c2e69692a23693a2a3c6324202d623d63343c2a26226324272765272"
                    "a282b2f20430a652e2c652a3124333a653e2b2027630c692b20283165286326302e27282f";

    std::string ans = XORAsciiAgainstAsciiStr(inputText, inputKey);

    std::cout << (ans == expected) << std::endl;
    std::cout << ans << std::endl;
    std::cout << expected << std::endl;
}