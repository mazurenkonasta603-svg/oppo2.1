#include "DataService.h"
#include <algorithm>

DataService::DataService(std::vector<FuelData> data)
    : data_(std::move(data)) {
}

void DataService::SortByPrice() {
    std::sort(data_.begin(), data_.end(),
        [](const FuelData& a, const FuelData& b) {
            return a.GetPrice() < b.GetPrice();
        });
}

std::vector<FuelData> DataService::FilterByFuel(const std::string& fuel) const {
    std::vector<FuelData> result;
    for (const auto& item : data_)
        if (item.GetFuelType() == fuel)
            result.push_back(item);
    return result;
}