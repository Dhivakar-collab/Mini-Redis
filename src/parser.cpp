#include "../include/parser.hpp"
#include <unordered_map>
#include <vector>
#include <utility>
#include <cctype>
#include <cstddef>


namespace {
    struct CommandSpec {
        std::size_t token_count;
        std::string usage;
        std::unique_ptr<Command>(*build)(std::vector<std::string>&);
    };

    void ToUpperCase(std::string& cmd) {
        for (char& c: cmd) {
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        }
    }

    std::unique_ptr<Command> Func_Set(std::vector<std::string>& tokens) {
        return std::make_unique<SetCommand>(std::move(tokens[1]), std::move(tokens[2]));
    }

    std::unique_ptr<Command> Func_Get(std::vector<std::string>& tokens) {
        return std::make_unique<GetCommand>(std::move(tokens[1]));
    }

    std::unique_ptr<Command> Func_Exists(std::vector<std::string>& tokens) {
        return std::make_unique<ExistsCommand>(std::move(tokens[1]));
    }

    std::unique_ptr<Command> Func_Del(std::vector<std::string>& tokens) {
        return std::make_unique<DelCommand>(std::move(tokens[1]));
    }

    std::unique_ptr<Command> Func_Exit(std::vector<std::string>&) {
        return std::make_unique<ExitCommand>();
    }


    std::unordered_map<std::string, CommandSpec>& get_pass() {
        static std::unordered_map<std::string, CommandSpec> pass = {
            {"SET", {3, "Usage: SET <key> <value>" , Func_Set}},
            {"GET", {2, "Usage: GET <key>", Func_Get}},
            {"EXISTS", {2, "Usage: EXISTS <key>", Func_Exists}},
            {"DEL", {2, "Usage: DEL <key>", Func_Del}},
            {"EXIT", {1, "Usage: EXIT", Func_Exit}},
            {"QUIT", {1, "Usage: QUIT", Func_Exit}}
        };

        return pass;
    }
}

std::unique_ptr<Command> parse(const std::string& line) {
    std::istringstream iss(line);

    std::vector<std::string> tokens;
    std::string word;
    while (iss >> word) tokens.push_back(std::move(word));

    if (tokens.empty()) {
        return std::make_unique<BlankCommand>();
    }

    ToUpperCase(tokens[0]);
    
    auto& pass = get_pass();
    auto it = pass.find(tokens[0]);

    if (it != pass.end()) {
        if (tokens.size() != it->second.token_count) return std::make_unique<ErrorCommand>("Error...Wrong no. of arguments for " 
            + it->first + "(expected " + std::to_string(it->second.token_count - 1) + ", got " + std::to_string(tokens.size() - 1) + ") " + it->second.usage); 

        return it->second.build(tokens);
    }
    else {
        return std::make_unique<ErrorCommand>("Error...Unknown Command " + tokens[0]);
    }
}