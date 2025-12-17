#include "FileIO.h"
#include "Parser.h"
#include <fstream>
#include <iostream>

std::vector<FuelData> ReadFuelDataFromFile(const std::string& filename) {
    std::ifstream file(filename);
    std::vector<FuelData> data;

    if (!file) {
        std::cerr << "File open error: " << filename << "\n";
        return data;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            FuelData parsed_data = ParseFuelData(line);
            if (parsed_data.IsValid()) {
                data.push_back(parsed_data);
            }
            // Ќевалидные записи просто игнорируютс€
        }
    }
    return data;
}