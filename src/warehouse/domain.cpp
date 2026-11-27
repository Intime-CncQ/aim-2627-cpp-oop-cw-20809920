#include "warehouse/domain.hpp"
#include <stdexcept>
#include <cctype>

namespace warehouse {

static bool has_leading_or_trailing_space(const std::string& s) {
    if (s.empty()) return false;
    return std::isspace(static_cast<unsigned char>(s.front())) || 
           std::isspace(static_cast<unsigned char>(s.back()));
}

void Inventory::add_station(const std::string& station_id, int stock) {
    if (station_id.empty() || has_leading_or_trailing_space(station_id)) {
        throw std::invalid_argument("Invalid station id");
    }
    if (stock < 0) {
        throw std::invalid_argument("Stock cannot be negative");
    }
    if (stations_.find(station_id) != stations_.end()) {
        throw std::invalid_argument("Station already exists");
    }

    PickStation s;
    s.id = station_id;
    s.stock = stock;
    s.robot_state = RobotState::idle;
    s.current_order_id = "";
    stations_.emplace(station_id, s);
}

std::optional<PickStation> Inventory::station(const std::string& station_id) const {
    auto it = stations_.find(station_id);
    if (it != stations_.end()) {
        return it->second;
    }
    return std::nullopt;
}

std::vector<PickStation> Inventory::stations() const {
    std::vector<PickStation> result;
    result.reserve(stations_.size());
    for (const auto& pair : stations_) {
        result.push_back(pair.second);
    }
    return result;
}

std::vector<PickStation> Inventory::available_for(const Order& order) const {
    std::vector<PickStation> result;
    if (order.quantity <= 0) {
        return result;
    }
    for (const auto& pair : stations_) {
        const auto& s = pair.second;
        if (s.robot_state == RobotState::idle && s.stock >= order.quantity) {
            result.push_back(s);
        }
    }
    return result;
}

bool Inventory::reserve(const Order& order, const std::string& station_id) {
    auto it = stations_.find(station_id);
    if (it == stations_.end()) return false;
    
    auto& s = it->second;
    
    if (order.quantity <= 0) return false;
    if (s.robot_state != RobotState::idle) return false;
    if (s.stock < order.quantity) return false;
    
    s.stock -= order.quantity;
    s.robot_state = RobotState::busy;
    s.current_order_id = order.id;
    
    return true;
}

bool Inventory::finish(const std::string& station_id, const std::string& order_id) {
    auto it = stations_.find(station_id);
    if (it == stations_.end()) return false;
    
    auto& s = it->second;
    
    if (s.robot_state != RobotState::busy) return false;
    if (s.current_order_id != order_id) return false;
    
    s.robot_state = RobotState::idle;
    s.current_order_id.clear();
    
    return true;
}

}  // namespace warehouse