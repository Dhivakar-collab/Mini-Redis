#pragma once

#include "store.hpp"
#include <string>

class Command {
public:
    virtual std::string execute(Store& store) = 0;
    Command() = default;
    virtual ~Command();

    Command(const Command&) = delete;
    Command& operator=(const Command&) = delete;
    virtual bool should_quit() const;
    virtual bool is_silent() const;
};

class SetCommand: public Command {
    std::string key_;
    std::string value_;

public:
    SetCommand(std::string key, std::string value);
    std::string execute(Store& store) override;
};

class GetCommand: public Command {
    std::string key_;

public:
    explicit GetCommand(std::string key);
    std::string execute(Store& store) override;
};

class DelCommand: public Command {
    std::string key_;

public:
    explicit DelCommand(std::string key);
    std::string execute(Store& store) override;
};

class ExistsCommand: public Command {
    std::string key_;

public:
    explicit ExistsCommand(std::string key);
    std::string execute(Store& store) override;
};

class ErrorCommand: public Command {
    std::string msg_;

public:
    explicit ErrorCommand(std::string msg);
    std::string execute(Store&) override;
};

class ExitCommand: public Command {
public:
    ExitCommand();
    std::string execute(Store&) override;
    bool should_quit() const override;
};

class BlankCommand: public Command {
public:
    BlankCommand();
    std::string execute(Store&) override;
    bool is_silent() const override;
};