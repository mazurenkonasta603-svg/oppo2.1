#include <iostream>
#include "FileIO.h"
#include "DataService.h"

int main() {
    auto data = ReadFuelDataFromFile("input.txt");
    if (data.empty()) return 1;

    DataService service(std::move(data));
    service.SortByPrice();

    std::string fuel;
    std::cout << "Enter the fuel type: ";
    std::getline(std::cin, fuel);

    auto filtered = service.FilterByFuel(fuel);
    for (const auto& item : filtered)
        std::cout << item.ToString() << '\n';

    return 0;
}