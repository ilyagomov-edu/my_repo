#include "interpreter.h"

Interpreter::Interpreter(size_t tape_size) : tape_(tape_size, 0) {
}

std::string Interpreter::Run(std::string_view code, std::string_view input) {
    int ptr = 0;
    int input_pos = 0;
    std::string res = "";
    std::vector<int> jump(code.size());
    std::vector<int> stack;

    for (int i = 0; i < code.size(); ++i) {
        if (code[i] == '[') {
            stack.push_back(i);
        } else if (code[i] == ']') {
            int open = stack.back();
            stack.pop_back();
            jump[open] = i;
            jump[i] = open;
        }
    }
    for (int i = 0; i < code.size(); ++i) {
        char cmd = code[i];
        if (cmd == '>') {
            ++ptr;
        } else if (cmd == '<') {
            --ptr;
        } else if (cmd == '+') {
            ++tape_[ptr];
        } else if (cmd == '-') {
            --tape_[ptr];
        } else if (cmd == '.') {
            res.push_back(static_cast<char>(tape_[ptr]));
        } else if (cmd == ',') {
            if (input_pos < input.size()) {
                tape_[ptr] = static_cast<uint8_t>(input[input_pos++]);
            } else {
                tape_[ptr] = 0;
            }
        } else if (cmd == '[') {
            if (tape_[ptr] == 0) {
                i = jump[i];
            }
        } else if (cmd == ']') {
            if (tape_[ptr] != 0) {
                i = jump[i];
            }
        }
    }
    return res;
}
