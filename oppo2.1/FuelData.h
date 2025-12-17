#pragma once
#include <string>

class FuelData {
public:
    FuelData() = default;
    FuelData(std::string fuel_type, std::string date, float price);

    const std::string& GetFuelType() const;
    const std::string& GetDate() const;
    float GetPrice() const;

    bool IsValid() const;
    std::string ToString() const;

private:
    std::string fuel_type_;
    std::string date_;
    float price_ = 0.0f;
};