#include "fs.h"
#include <emscripten.h>

#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <cstdio>

static FileSystem fs;
static std::string output;

std::vector<std::string> tokenize(const std::string& line) {
    std::istringstream iss(line);
    std::vector<std::string> tokens;
    std::string token;

    while (iss >> token)
        tokens.push_back(token);

    return tokens;
}

std::string joinFrom(const std::vector<std::string>& tokens,
                     size_t from) {
    std::string result;

    for (size_t i = from; i < tokens.size(); i++) {
        if (i > from) result += " ";
        result += tokens[i];
    }

    return result;
}

template <typename Function>
const char* captureOutput(Function action) {
    std::ostringstream captured;
    auto* oldOut = std::cout.rdbuf(captured.rdbuf());
    auto* oldErr = std::cerr.rdbuf(captured.rdbuf());

    action();

    std::cout.rdbuf(oldOut);
    std::cerr.rdbuf(oldErr);

    output = captured.str();
    return output.c_str();
}

extern "C" {

EMSCRIPTEN_KEEPALIVE
const char* init_fs() {
    return captureOutput([]() {
        fs.format("disk.img");
    });
}

EMSCRIPTEN_KEEPALIVE
const char* get_current_path() {
    return captureOutput([]() {
        fs.pwd();
    });
}

EMSCRIPTEN_KEEPALIVE
const char* reset_fs() {
    return captureOutput([]() {
        fs.unmount();
        std::remove("disk.img");
        fs.format("disk.img");
    });
}

EMSCRIPTEN_KEEPALIVE
const char* run_command(const char* input) {
    return captureOutput([&]() {
        std::string line(input);
        auto tokens = tokenize(line);

        if (tokens.empty()) return;

        const std::string& cmd = tokens[0];

        if (cmd == "help") {
            std::cout
                << "Available commands:\n"
                << "mkdir <name>\n"
                << "rmdir <name>\n"
                << "cd <name|..>\n"
                << "ls\n"
                << "tree\n"
                << "pwd\n"
                << "touch <name>\n"
                << "write <name> <text>\n"
                << "append <name> <text>\n"
                << "cat <name>\n"
                << "rm <name>\n"
                << "stat <name>\n"
                << "df\n"
                << "clear\n"
                << "reset\n"
                << "help\n";
        }
        else if (cmd == "mkdir" && tokens.size() >= 2)
            fs.mkdir(tokens[1]);

        else if (cmd == "rmdir" && tokens.size() >= 2)
            fs.rmdir(tokens[1]);

        else if (cmd == "cd" && tokens.size() >= 2)
            fs.cd(tokens[1]);

        else if (cmd == "ls")
            fs.ls();

        else if (cmd == "tree")
            fs.tree();

        else if (cmd == "pwd")
            fs.pwd();

        else if (cmd == "touch" && tokens.size() >= 2)
            fs.touch(tokens[1]);

        else if (cmd == "write" && tokens.size() >= 2)
            fs.writeFile(tokens[1], joinFrom(tokens, 2), false);

        else if (cmd == "append" && tokens.size() >= 2)
            fs.writeFile(tokens[1], joinFrom(tokens, 2), true);

        else if (cmd == "cat" && tokens.size() >= 2)
            fs.catFile(tokens[1]);

        else if (cmd == "rm" && tokens.size() >= 2)
            fs.rm(tokens[1]);

        else if (cmd == "stat" && tokens.size() >= 2)
            fs.stat(tokens[1]);

        else if (cmd == "df")
            fs.dfInfo();

        else if (cmd == "clear")
            std::cout << "__CLEAR__";

        else if (cmd == "reset")
            std::cout << "Use the Reset button to format a fresh disk.\n";

        else
            std::cout << "Unknown command or invalid arguments. Type 'help'.\n";
    });
}

}
