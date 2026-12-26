// يقرأ أسطرًا من stdin ويطبع رموز Unicode بعد التشكيل، سطرًا بسطر
#include "ArabicShaper.h"
#include <cstdio>
#include <iostream>
int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        for (int c : ArabicShaper::shape(line)) printf("%X ", c);
        printf("\n");
    }
}
