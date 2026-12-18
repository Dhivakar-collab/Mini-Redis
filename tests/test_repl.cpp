#include "../include/repl.hpp"
#include "../include/store.hpp"
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

static std::string session(const std::string& input) {
    Store s;
    std::istringstream in(input);
    std::ostringstream out;
    run_repl(in, out, s, false);
    return out.str();
}

int main() {
    // basics: state carries across lines
    assert(session("SET a 1\nGET a\n") == "OK\n1\n");
    assert(session("GET a\n") == "(nil)\n");
    assert(session("SET a 1\nDEL a\nDEL a\n") == "OK\n1\n0\n");

    // exit and quit stop the loop; later lines never run
    assert(session("SET a 1\nexit\nGET a\n") == "OK\n");
    assert(session("QUIT\nGET a\n") == "");
    assert(session("  ExIt  \nGET a\n") == "");

    // end of input without exit, and without a trailing newline
    assert(session("SET a 1") == "OK\n");
    assert(session("") == "");

    // blank lines print nothing
    assert(session("\n   \n\nSET a 1\n") == "OK\n");

    // errors print and the loop continues
    std::string r = session("FLY\nSET a 1\nGET a\n");
    assert(r.rfind("Error", 0) == 0);
    assert(r.find("OK\n1\n") != std::string::npos);

    // windows line endings
    assert(session("SET a 1\r\nGET a\r\n") == "OK\n1\n");

    // a value that looks like exit is just a value
    assert(session("SET k exit\nGET k\n") == "OK\nexit\n");

    std::cout << "All REPL tests passed\n";
}