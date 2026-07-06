#ifndef CARE_TYPE_H
#define CARE_TYPE_H

#include <string>
#include <stdexcept>

enum class CareType {
    WATERING,
    FERTILIZING,
    REPOTTING,
    PRUNING,
    TREATMENT
};

inline std::string careTypeToString(CareType type) {
    switch (type) {
        case CareType::WATERING: return "WATERING";
        case CareType::FERTILIZING: return "FERTILIZING";
        case CareType::REPOTTING: return "REPOTTING";
        case CareType::PRUNING: return "PRUNING";
        case CareType::TREATMENT: return "TREATMENT";
        default: return "UNKNOWN";
    }
}

inline CareType stringToCareType(const std::string& str) {
    if (str == "WATERING") return CareType::WATERING;
    if (str == "FERTILIZING") return CareType::FERTILIZING;
    if (str == "REPOTTING") return CareType::REPOTTING;
    if (str == "PRUNING") return CareType::PRUNING;
    if (str == "TREATMENT") return CareType::TREATMENT;
    throw std::invalid_argument("Unknown CareType string");
}

#endif // CARE_TYPE_H
