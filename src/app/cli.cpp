#include "app/cli.hpp"

#include <iostream>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <cctype>

namespace app {
namespace {

}  // namespace

std::string normalize_sku(const std::string& sku) {
    size_t first = sku.find_first_not_of(" \t\n\r\f\v");
    if (first == std::string::npos) {
        return ""; 
    }
    
    size_t last = sku.find_last_not_of(" \t\n\r\f\v");
    
    std::string result = sku.substr(first, last - first + 1);
    
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::toupper(c); });
                   
    return result;
}

bool valid_station_id(const std::string& station_id) {
    if (station_id.empty()) return false;
    return std::none_of(station_id.begin(), station_id.end(),
                        [](unsigned char c) {
                            return std::isspace(c);
                        });
}

bool valid_order_id(const std::string& order_id) {
    if (order_id.empty()) return false;
    return std::none_of(order_id.begin(), order_id.end(),
                        [](unsigned char c) {
                            return std::isspace(c);
                        });
}

int run() {
    std::cout << "Use the ROS 2 demo package for the end-to-end runtime.\n";
    return 0;
}

int print_trace(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "--trace") {
        std::cout << "TRACE command is reserved for grading\n";
        return 0;
    }
    return run();
}

}  // namespace app