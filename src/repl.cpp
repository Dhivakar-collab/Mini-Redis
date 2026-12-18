#include "../include/repl.hpp"
#include "../include/parser.hpp"
#include <string>

void run_repl(std::istream& in, std::ostream& out, Store& store, bool show_prompt) {
    if (show_prompt) {
        out << "> ";
    }
    std::string line;
    while(std::getline(in, line)) {
        std::unique_ptr<Command> cmd = parse(line);
        if (cmd->should_quit()) break;
        else if (!cmd->print_blank()) out << cmd->execute(store) << '\n';
        if (show_prompt) {
            out << "> "; out.flush();
        }
    }
}