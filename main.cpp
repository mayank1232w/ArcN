#include <iostream>
#include "lexer/lexer.h"

int main() {
    Lexer lexer(ARCN_SOURCE_DIR "/example/example.an");

    for (auto token : lexer.tokenize()) {
        std::cout << token.value << std::endl;
    }
}
