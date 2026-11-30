#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    {
        std::ifstream file("zprava.txt");
        if (!file) throw std::runtime_error("I/O");
        std::string line;
        std::getline(file, line);
        std::cout << line << '\n';
    }  // zde proběhne destruktor
}
