#include <cstddef>
#include <iostream>
#include <set>
#include <stack>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#include <ranges>

class Interpreter {
public:
    inline static const std::set<char> VALID_CHARS { '<', '>', '+', '-', '.', ',', '[', ']' };
public:
    Interpreter(std::size_t size = 10'000) : tape(size, 0) {
    }

    void run(std::string_view source_code) {
        std::string instructions {
            source_code 
            | std::ranges::views::filter([](char c) { return VALID_CHARS.count(c); })
            | std::ranges::to<std::string>()
        };

        auto jump_table { build_jump_table(instructions) };

        for (size_t ip {}; ip < instructions.size(); ip++) {
            char instruction { instructions[ip] };
            switch (instruction) {
                case '<':
                    if (pointer == 0)
                        throw std::out_of_range("cant have a -ve pointer");
                    pointer--;
                    break;

                case '>':
                    pointer++;
                    if (pointer >= tape.size())
                        throw std::out_of_range("cant have a pointer thats bigger than the tape size");
                    break;
                
                case '+':
                    tape[pointer]++;
                    break;
                
                case '-':
                    tape[pointer]--;
                    break;
                
                case '.':
                    std::cout << tape[pointer];
                    // std::cout << static_cast<char>(tape[pointer]);
                    break;
                
                case ',':
                    tape[pointer] = static_cast<unsigned char>(std::cin.get());
                    break;
                
                case '[':
                    if (tape[pointer] == 0)
                        ip = jump_table[ip];
                    break;
                
                case ']':
                    if (tape[pointer] != 0)
                        ip = jump_table[ip];
                    break;
            };
        }
    }

private:
    std::vector<std::size_t> build_jump_table (std::string_view instructions ) {
        std::vector<std::size_t> jump_table(instructions.size());
        std::stack<std::size_t> st {};

        for (size_t i {}; i < instructions.size(); i++) {
            if (instructions[i] == '[') {
                st.push(i);
            } else if (instructions[i] == ']') {
                if (st.empty())
                    throw std::logic_error("a closing bracket has no matching opening bracket");

                auto open_idx { st.top() };
                st.pop();

                jump_table[open_idx] = i;
                jump_table[i] = open_idx;
            }
        }
        if (!st.empty())
            throw std::logic_error("a opening bracket has no matching closing bracket");

        return jump_table;
    }

private:
    std::vector<unsigned char> tape {};
    std::size_t pointer {};
};

int main() {
    Interpreter interpreter {};
    interpreter.run("++++++++++[>+++++++>++++++++++>+++>+<<<<-]>++.>+.+++++++..+++.>++.<<+++++++++++++++.>.+++.------.--------.>+.>.");
    return 0;
}


// hello world in chutiya interpreter
// ++++++++++[>+++++++>++++++++++>+++>+<<<<-]>++.>+.+++++++..+++.>++.<<+++++++++++++++.>.+++.------.--------.>+.>.
