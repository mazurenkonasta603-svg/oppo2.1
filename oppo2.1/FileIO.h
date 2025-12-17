#pragma once
#include <vector>
#include <string>
#include "FuelData.h"

std::vector<FuelData> ReadFuelDataFromFile(const std::string& filename);