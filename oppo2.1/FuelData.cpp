#include "FuelData.h"
#include <sstream>
#include <iomanip>
#include <regex>
#include <charconv>
#include <cctype>
#include <string>

static std::string Trim(const std::string& str) {
    const size_t first = str.find_first_not_of(' ');
    if (first == std::string::npos) {
        return {};
    }
    const size_t last = str.find_last_not_of(' ');
    return str.substr(first, (last - first + 1));
}

static bool IsValidDate(const std::string& dateStr) {
    if (dateStr.empty()) return false;

    std::regex date_pattern(R"((\d{4})[-./](\d{1,2})[-./](\d{1,2})|(\d{1,2})[-./](\d{1,2})[-./](\d{4}))");
    std::smatch matches;

    if (std::regex_match(dateStr, matches, date_pattern)) {
        int year = 0, month = 0, day = 0;

        if (matches[1].matched) {
            year = std::stoi(matches[1].str());
            month = std::stoi(matches[2].str());
            day = std::stoi(matches[3].str());
        }
        else {
            day = std::stoi(matches[4].str());
            month = std::stoi(matches[5].str());
            year = std::stoi(matches[6].str());
        }

        if (month < 1 || month > 12 || day < 1) return false;
        if (year < 1900 || year > 2027) return false;

        int days_in_month = 31;
        if (month == 4 || month == 6 || month == 9 || month == 11) {
            days_in_month = 30;
        }
        else if (month == 2) {
            bool is_leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
            days_in_month = is_leap ? 29 : 28;
        }

        return day <= days_in_month;
    }
    return false;
}

FuelData::FuelData(std::string fuel_type, std::string date, float price)
    : fuel_type_(Trim(std::move(fuel_type))), date_(std::move(date)), price_(0.0f) {

    if (fuel_type_.empty() || !IsValidDate(date_) || price < 0.0f) {
        fuel_type_.clear();
        date_.clear();
        price_ = 0.0f;
    }
    else {
        price_ = price;
    }
}

const std::string& FuelData::GetFuelType() const { return fuel_type_; }
const std::string& FuelData::GetDate() const { return date_; }
float FuelData::GetPrice() const { return price_; }

bool FuelData::IsValid() const {
    return !fuel_type_.empty() && !date_.empty() && price_ >= 0.0f;
}
std::string FuelData::ToString() const {
    if (IsValid()) {
        std::ostringstream os;
        os << "Fuel: " << fuel_type_
            << " | Date: " << date_
            << " | Price: " << std::fixed << std::setprecision(2) << price_;
        return os.str();
    }
    return "Invalid data entry (fuel type, date, or price).";
}