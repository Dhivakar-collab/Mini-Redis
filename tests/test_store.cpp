#include "../include/store.hpp"
#include <cassert>
#include <iostream>

int main() {
    Store s;
    assert(s.size() == 0);
    assert(!(s.get("a").has_value()));
    assert(!s.exists("a"));
    assert(!s.del("a"));

    s.set("a", "1");
    assert(s.get("a").value() == "1");
    assert(s.exists("a"));
    assert(s.size() == 1);
    
    s.set("a", "2");
    assert(s.get("a").value() == "2");
    assert(s.size() == 1);
    
    s.set("empty", "");
    assert(s.exists("empty"));
    assert(s.get("empty").has_value());

    assert(s.del("a"));
    assert(!s.del("a"));
    assert(!s.exists("a"));

    const Store& cs = s;
    assert(cs.exists("empty"));

    std::cout << "All Store tests passed\n";
}   