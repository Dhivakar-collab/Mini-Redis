#include "../include/Command.hpp"
#include <utility>
#include <optional>

Command::~Command() = default;
bool Command::should_quit() const {
    return false;
}

bool Command::is_silent() const {
    return false;
}

// SetCommand functions
SetCommand::SetCommand(std::string key, std::string value)
: key_(std::move(key)), value_(std::move(value)) {}

std::string SetCommand::execute(Store& store) {
    store.set(key_, value_);
    return "OK";
}

// GetComand functions
GetCommand::GetCommand(std::string key): key_(std::move(key)) {}

std::string GetCommand::execute(Store& store) {
    std::optional<std::string> value = store.get(key_);
    if (value.has_value()) {
        return std::move(value.value());
    }
    return "(nil)";
}

// DelCommand functions
DelCommand::DelCommand(std::string key): key_(std::move(key)) {}

std::string DelCommand::execute(Store& store) {
    if (store.del(key_)) {
        return "1";
    }
    return "0";
}

// ExistsCommand functions
ExistsCommand::ExistsCommand(std::string key): key_(std::move(key)) {}

std::string ExistsCommand::execute(Store& store) {
    if (store.exists(key_)) {
        return "1";
    }
    return "0";
}

// ErrorCommand functions
ErrorCommand::ErrorCommand(std::string msg): msg_(std::move(msg)) {}

std::string ErrorCommand::execute(Store&) {
    return msg_;
}

// ExitCommand functions
ExitCommand::ExitCommand() {}

std::string ExitCommand::execute(Store&) {return "";}

bool ExitCommand::should_quit() const {
    return true;
}

// BlankCommand functions 
bool BlankCommand::is_silent() const {
    return true;
}

BlankCommand::BlankCommand() {}

std::string BlankCommand::execute(Store&) {return "";}