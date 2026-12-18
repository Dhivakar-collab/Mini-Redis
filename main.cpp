
#include "./include/store.hpp"
#include "./include/repl.hpp"

int main() {
    Store s;

    run_repl(std::cin, std::cout, s);
    return 0;
}