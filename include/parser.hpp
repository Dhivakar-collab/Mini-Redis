#pragma once

#include "Command.hpp"
#include <string>
#include <sstream>
#include <memory>

std::unique_ptr<Command> parse(const std::string& line);