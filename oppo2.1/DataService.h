#pragma once
#include "FuelData.h"
#include <vector>
#include <string>

class DataService {
public:
    explicit DataService(std::vector<FuelData> data);

    void SortByPrice();
    std::vector<FuelData> FilterByFuel(const std::string& fuel) const;

private:
    std::vector<FuelData> data_;
};