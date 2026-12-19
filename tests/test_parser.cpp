#include "../include/Command.hpp"
#include "../include/parser.hpp"
#include "../include/store.hpp"
#include <iostream>
#include <string>
#include <cassert>

static std::string run(Store& s, const std::string& line) {
    return parse(line)->execute(s);
}

static bool is_err(const std::string& r) {
    return r.rfind("Error", 0) == 0;
}

int main() {
    Store s;

    assert(run(s, "SET a 1") == "OK");
    assert(run(s, "GET a") == "1");
    assert(run(s, "EXISTS a") == "1");
    assert(run(s, "DEL a") == "1");
    assert(run(s, "DEL a") == "0");
    assert(run(s, "GET a") == "(nil)");

    // command names ignore case, keys do not
    assert(run(s, "set Key v") == "OK");
    assert(run(s, "GeT Key") == "v");
    assert(run(s, "get key") == "(nil)");

    // values keep their case
    assert(run(s, "SET m MiXeD") == "OK");
    assert(run(s, "GET m") == "MiXeD");

    // whitespace
    assert(run(s, "   SET   x    10   ") == "OK");
    assert(run(s, "\tGET\tx") == "10");

    // errors
    // assert(is_err(run(s, "")));
    // assert(is_err(run(s, "    ")));
    assert(is_err(run(s, "FLY a")));
    assert(is_err(run(s, "GET")));
    assert(is_err(run(s, "GET a b")));
    assert(is_err(run(s, "SET a")));
    assert(is_err(run(s, "SET a b c")));
    assert(is_err(run(s, "DEL")));
    assert(is_err(run(s, "EXISTS")));

    // parse never returns null
    assert(parse("") != nullptr);
    assert(parse("???") != nullptr);

    // errors must not touch the store
    std::size_t before = s.size();
    run(s, "SET onlykey");
    run(s, "BOGUS a b");
    assert(s.size() == before);

    // commands are independent and repeatable
    auto c1 = parse("SET q 1");
    auto c2 = parse("SET q 2");
    c1->execute(s);
    c2->execute(s);
    assert(run(s, "GET q") == "2");
    c1->execute(s);
    assert(run(s, "GET q") == "1");

    // errors keep the agreed prefix
    assert(run(s, "GET").rfind("Error", 0) == 0);
    assert(run(s, "FLY a").rfind("Error", 0) == 0);

    // responses carry no trailing newline
    assert(run(s, "SET nl 1") == "OK");
    assert(run(s, "GET nl") == "1");

    // refactor must not change behavior: same result for every command, any case
    assert(run(s, "exists nl") == "1");
    assert(run(s, "dEl nl") == "1");
    assert(run(s, "del nl") == "0");

    assert(run(s, "GET").find("GET <key>") != std::string::npos);
    assert(run(s, "SET a").find("SET <key> <value>") != std::string::npos);
    assert(run(s, "FLY a").find("FLY") != std::string::npos);

    std::cout << "All Parser tests passed\n";
}