#include "Parser.h"
#include <regex>
#include <algorithm>
#include <charconv>

FuelData ParseFuelData(const std::string& input) {
    std::string tmp = input;
    std::smatch m;

    std::string fuel;
    std::regex fuel_re("\"([^\"]+)\"");
    if (std::regex_search(tmp, m, fuel_re)) {
        fuel = m[1].str();
        tmp.replace(m.position(0), m.length(0), " ");
    }

    std::string date;
    std::regex date_re("(\\d{4}[-./]\\d{1,2}[-./]\\d{1,2}|\\d{1,2}[-./]\\d{1,2}[-./]\\d{4})");
    if (std::regex_search(tmp, m, date_re)) {
        date = m[0].str();
        tmp.replace(m.position(0), m.length(0), " ");
    }

    std::string price_str;
    std::regex price_dec_re("[-+]?\\d+[.,]\\d+");
    std::regex price_int_re("[-+]?\\d+");

    if (std::regex_search(tmp, m, price_dec_re)) {
        price_str = m[0].str();
    }
    else if (std::regex_search(tmp, m, price_int_re)) {
        price_str = m[0].str();
    }

    std::replace(price_str.begin(), price_str.end(), ',', '.');

    float price = 0.0f;
    bool price_valid = false;
    if (!price_str.empty()) {
        const char* start = price_str.data();
        const char* end = start + price_str.size();
        std::from_chars_result result = std::from_chars(start, end, price);
        if (result.ec == std::errc() && result.ptr == end) { 
            if (price >= 0.0f) {
                price_valid = true;
            }
        }
    }

    if (!fuel.empty() && !date.empty() && price_valid) {
        return FuelData(fuel, date, price);
    }
    else {
        return FuelData(); 
    }

    return FuelData(fuel, date, price);
}