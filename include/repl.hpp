#pragma once

#include "store.hpp"
#include <iostream>
#include <string>

void run_repl(std::istream& in, std::ostream& out, Store& store, bool show_prompt=true);