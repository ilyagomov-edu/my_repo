#include "interpreter.h"

Interpreter::Interpreter(size_t tape_size) : tape_(tape_size, 0) {
}

std::string Interpreter::Run(std::string_view code, std::string_view input) {
    int ptr = 0;
    int input_pos = 0;
    std::string res;
    std::vector<int> jump(code.size());
    std::vector<int> stack;

    for (int i = 0; i < code.size(); ++i) {

        if (code[i] == '[') {
            stack.push_back(i);
        }

        else if (code[i] == ']') {
            int open = stack.back();
            stack.pop_back();
            jump[open] = i;
            jump[i] = open;
        }
    }
    for (int i = 0; i < code.size(); ++i) {
        switch (code[i]) {
            case '>':
                ++ptr;
                break;

            case '<':
                --ptr;
                break;

            case '+':
                ++tape_[ptr];
                break;

            case '-':
                --tape_[ptr];
                break;

            case '.':
                res.push_back(static_cast<char>(tape_[ptr]));
                break;

            case ',':
                if (input_pos < input.size()) {
                    tape_[ptr] = static_cast<uint8_t>(input[input_pos++]);
                } else {
                    tape_[ptr] = 0;
                }
                break;

            case '[':
                if (tape_[ptr] == 0) {
                    i = jump[i];
                }
                break;

            case ']':
                if (tape_[ptr] != 0) {
                    i = jump[i];
                }
                break;
        }
    }
    return res;
}
