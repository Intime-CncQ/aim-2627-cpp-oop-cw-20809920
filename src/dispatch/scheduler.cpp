#include "dispatch/scheduler.hpp"

#include <algorithm>
#include <stdexcept>
#include <cctype>

namespace dispatch {
namespace {
bool is_valid_id(const std::string& id) {
    if (id.empty()) return false;
    return std::none_of(id.begin(), id.end(),
                        [](unsigned char c) {
                            return std::isspace(c);
                        });
}
} // namespace

Scheduler::Scheduler(warehouse::Inventory& inventory,
                     std::unique_ptr<DispatchPolicy> policy,
                     audit::Trace& trace)
    : inventory_(inventory), policy_(std::move(policy)), trace_(trace) {
    if (!policy_) {
        throw std::invalid_argument("dispatch policy cannot be null");
    }
}

DispatchDecision Scheduler::submit(const warehouse::Order& order) {
    if (!is_valid_id(order.id)) {
        return {false, order.id, "", "invalid order id"};
    }
    if (order.quantity <= 0) {
        return {false, order.id, "", "invalid quantity"};
    }

    auto candidates = inventory_.available_for(order);
    if (candidates.empty()) {
        return {false, order.id, "", "no available station"};
    }

    auto chosen_id_opt = policy_->select(order, candidates);
    if (!chosen_id_opt.has_value()) {
        return {false, order.id, "", "policy failed to select"};
    }
    std::string chosen_id = chosen_id_opt.value();


    if (!inventory_.reserve(order, chosen_id)) {
        return {false, order.id, "", "reserve failed"};
    }

    trace_.append("DISPATCH " + order.id + " " + chosen_id);

    return {true, order.id, chosen_id, ""};
}

std::vector<DispatchDecision> Scheduler::submit_all(
    const std::vector<warehouse::Order>& orders) {
    std::vector<DispatchDecision> results;
    results.reserve(orders.size());
    for (const auto& order : orders) {
        results.push_back(submit(order));
    }
    return results;
}

bool Scheduler::complete(const std::string& station_id,
                         const std::string& order_id,
                         std::string& failure_reason) {
    if (!is_valid_id(station_id) || !is_valid_id(order_id)) {
        failure_reason = "invalid id";
        return false;
    }

    if (!inventory_.finish(station_id, order_id)) {
        failure_reason = "station not found, not busy, or order mismatch";
        return false;
    }

    trace_.append("COMPLETE " + order_id + " " + station_id);
    
    failure_reason.clear();
    return true;
}

}  // namespace dispatch