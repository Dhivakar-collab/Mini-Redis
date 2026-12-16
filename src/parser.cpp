#include "../include/parser.hpp"
#include <unordered_map>
#include <functional>
#include <vector>
#include <utility>
#include <cctype>

namespace {
    void ToUpperCase(std::string& cmd) {
        for (char& c: cmd) {
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        }
    }

    std::unique_ptr<Command> Func_Set(std::vector<std::string>& tokens) {
        // if (tokens.size() != 3) {
        //     return std::make_unique<ErrorCommand>("Error...The format is SET <key> <value>");
        // }

        return std::make_unique<SetCommand>(std::move(tokens[1]), std::move(tokens[2]));
    }

    std::unique_ptr<Command> Func_Get(std::vector<std::string>& tokens) {
        // if (tokens.size() != 2) {
        //     return std::make_unique<ErrorCommand>("Error...The format is GET <key>");
        // }

        return std::make_unique<GetCommand>(std::move(tokens[1]));
    }

    std::unique_ptr<Command> Func_Exists(std::vector<std::string>& tokens) {
        // if (tokens.size() != 2) {
        //     return std::make_unique<ErrorCommand>("Error...The format is EXISTS <key>");
        // }

        return std::make_unique<ExistsCommand>(std::move(tokens[1]));
    }

    std::unique_ptr<Command> Func_Del(std::vector<std::string>& tokens) {
        // if (tokens.size() != 2) {
        //     return std::make_unique<ErrorCommand>("Error...The format is DEL <key>");
        // }

        return std::make_unique<DelCommand>(std::move(tokens[1]));
    }


    std::unordered_map<std::string, std::pair<size_t ,std::function<std::unique_ptr<Command>(std::vector<std::string>&)>>>& get_pass() {
        static std::unordered_map<std::string, std::pair<size_t, std::function<std::unique_ptr<Command>(std::vector<std::string>&)>>> pass;
        pass["SET"] = {3, Func_Set};
        pass["GET"] = {2, Func_Get};
        pass["EXISTS"] = {2, Func_Exists};
        pass["DEL"] = {2, Func_Del};

        return pass;
    }
}

std::unique_ptr<Command> parse(const std::string& line) {
    std::istringstream iss(line);

    std::vector<std::string> tokens;
    std::string word;
    while (iss >> word) tokens.push_back(std::move(word));

    if (tokens.empty()) {
        return std::make_unique<ErrorCommand>("Error...Empty line");
    }

    ToUpperCase(tokens[0]);
    
    auto pass = get_pass();
    auto it = pass.find(tokens[0]);

    if (it != pass.end()) {
        if (tokens.size() != it->second.first) return std::make_unique<ErrorCommand>("Error...Wrong no. of arguements for " 
            + it->first + "(expected " + std::to_string(it->second.first) + ", got " + std::to_string(tokens.size()) + ")"); 
            
        return it->second.second(tokens);
    }
    else {
        return std::make_unique<ErrorCommand>("Error...Unknown Command " + tokens[0]);
    }
}