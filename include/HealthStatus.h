#ifndef HEALTH_STATUS_H
#define HEALTH_STATUS_H

#include <string>
#include <stdexcept>

enum class HealthStatus {
    EXCELLENT,
    GOOD,
    FAIR,
    POOR,
    CRITICAL
};

inline std::string healthStatusToString(HealthStatus status) {
    switch (status) {
        case HealthStatus::EXCELLENT: return "EXCELLENT";
        case HealthStatus::GOOD: return "GOOD";
        case HealthStatus::FAIR: return "FAIR";
        case HealthStatus::POOR: return "POOR";
        case HealthStatus::CRITICAL: return "CRITICAL";
        default: return "UNKNOWN";
    }
}

inline HealthStatus stringToHealthStatus(const std::string& str) {
    if (str == "EXCELLENT") return HealthStatus::EXCELLENT;
    if (str == "GOOD") return HealthStatus::GOOD;
    if (str == "FAIR") return HealthStatus::FAIR;
    if (str == "POOR") return HealthStatus::POOR;
    if (str == "CRITICAL") return HealthStatus::CRITICAL;
    throw std::invalid_argument("Unknown HealthStatus string");
}

#endif // HEALTH_STATUS_H
