#include "../include/repl.hpp"
#include "../include/parser.hpp"
#include <string>

void run_repl(std::istream& in, std::ostream& out, Store& store, bool show_prompt) {
    
    std::string line;
    while(true) {
        if (show_prompt) {
            out << "> "; out.flush();
        }
        if(!std::getline(in, line)) break;
        std::unique_ptr<Command> cmd = parse(line);
        if (cmd->should_quit()) break;
        else if (!cmd->is_silent()) out << cmd->execute(store) << '\n';
    }
}