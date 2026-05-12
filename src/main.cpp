#include <iostream>
#include <vector>
#include <string>
#include "lib.h"

int main() 
{
    std::vector<std::string> input_lines;
    std::string line;

    std::cout << "Wklej dane wejściowe (zakończ używając Ctrl+D na Linux/Mac lub Ctrl+Z i Enter na Windows):\n";

    // Read all lines from standard input until End Of File (EOF)
    while (std::getline(std::cin, line)) {
        input_lines.push_back(line);
    }

    // Safety check for empty input
    if (input_lines.empty()) {
        std::cerr << "Błąd: Brak danych wejściowych!\n";
        return 1;
    }

    Train train;

    try {
        // 1. Feed the raw ASCII map into your parser
        train.parse_input(input_lines);

        // 2. Run your Dijkstra logic to find and patch the missing weights
        train.calculate();

        // 3. Print the perfectly formatted output
        std::cout << "\n--- WYNIK ---\n\n";
        std::cout << train << '\n';

    } catch (const std::exception& e) {
        // This will catch the logic_error we added if something executes out of order
        std::cerr << "\n[CRITICAL ERROR]: " << e.what() << '\n';
        return 1;
    }

    return 0;
}