#include "../include/store.hpp"
#include "../include/Command.hpp"
#include <iostream>
#include <cassert>
#include <memory>
#include <vector>

struct Spy:Command {
    static int destroyed;
    ~Spy() override {destroyed++;}
    std::string execute(Store&) override {return "Spy";}
};
int Spy::destroyed = 0;

int main() {
    Store s;

    std::unique_ptr<Command> set = std::make_unique<SetCommand>("a", "1");
    assert(set->execute(s) == "OK");
    assert(s.exists("a"));

    std::unique_ptr<Command> get = std::make_unique<GetCommand>("a");
    assert(get->execute(s) == "1");

    assert(std::make_unique<GetCommand>("zzz")->execute(s) == "(nil)");

    assert(SetCommand("e", "").execute(s) == "OK");
    assert(GetCommand("e").execute(s) == "");
    assert(GetCommand("nope").execute(s) == "(nil)");

    assert(ExistsCommand("a").execute(s) == "1");
    assert(ExistsCommand("nope").execute(s) == "0");

    assert(DelCommand("a").execute(s) == "1");
    assert(DelCommand("a").execute(s) == "0");
    assert(ExistsCommand("a").execute(s) == "0");

    SetCommand("k", "v1").execute(s);
    SetCommand("k", "v2").execute(s);
    assert(GetCommand("k").execute(s) == "v2");

    std::vector<std::unique_ptr<Command>> batch;
    batch.push_back(std::make_unique<SetCommand>("x", "10"));
    batch.push_back(std::make_unique<GetCommand>("x"));
    batch.push_back(std::make_unique<DelCommand>("x"));
    batch.push_back(std::make_unique<GetCommand>("x"));
    const char* expected[] = {"OK", "10", "1", "(nil)"};
    for (size_t i = 0; i < batch.size(); i++) 
        assert(batch[i]->execute(s) == expected[i]);
    
    {
        std::unique_ptr<Command> p = std::make_unique<Spy>();
    }
    assert(Spy::destroyed == 1);

    std::cout << "All Command tests passed\n";
}
