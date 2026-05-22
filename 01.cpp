#include <cmath>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <format>

std::string read_file(const std::string &filename) {
    std::ifstream input(filename);

    if (!input) {
        throw std::runtime_error("Could not open file: " + filename);
    }

    std::ostringstream buffer;
    buffer << input.rdbuf();
    return buffer.str();
}

void process(std::string content) {
    std::cout << "Content of the file:" << std::endl;
    std::istringstream is(content);
    is.str(content);
    // std::getline(is, content);
    int count = 0;
    int position = 50;
    for (std::string line; std::getline(is, line);) {
        std::cout << line << std::endl;

        const std::regex txt_regex("^([LR])(\\d+)$");
        std::smatch pieces_match;
        if (std::regex_match(line, pieces_match, txt_regex)) {
            std::size_t pos = 0;
            const int t{std::stoi(pieces_match[2].str(), &pos)};
            pieces_match[2].str(); // number

            // match L or R from pieces_match[1].str()
            const char direction = pieces_match[1].str()[0];
            int dir = 0;
            ;
            switch (direction) {
            case 'L':
                std::cout << "Turn left " << t << " steps" << std::endl;
                dir = -1;
                break;
            case 'R':
                std::cout << "Turn right " << t << " steps" << std::endl;
                dir = 1;
                break;
            default:
                std::cerr << "Unknown direction: " << direction << std::endl;
            }
            position += dir * t;
            while (position < 0) {
                position += 100;
            }
            position = position % 100;

            if (position == 0) {
                count++;
            }

            std::cout << "Current position: " << position << std::endl;

            // for (std::size_t i = 0; i < pieces_match.size(); i++) {
            // 	std::ssub_match sub_match = pieces_match[i];
            // 	std::string piece = sub_match.str();
            // 	std::cout << ":" << piece << std::endl;
            // }
        }
    }
    std::cout << "Count: " << count << std::endl;
}

void process2(std::string content) {
    std::cout << "Content of the file:" << std::endl;
    std::istringstream is(content);
    is.str(content);
    // std::getline(is, content);
    int count = 0;
    int position = 50;
    int prev_position = position;
    for (std::string line; std::getline(is, line);) {
        std::cout << line << std::endl;

        const std::regex txt_regex("^([LR])(\\d+)$");
        std::smatch pieces_match;
        if (std::regex_match(line, pieces_match, txt_regex)) {
            std::size_t pos = 0;
            int t{std::stoi(pieces_match[2].str(), &pos)};
            pieces_match[2].str(); // number

            // match L or R from pieces_match[1].str()
            const char direction = pieces_match[1].str()[0];
            int dir = 0;
            ;
            switch (direction) {
            case 'L':
                std::cout << "Turn left " << t << " steps" << std::endl;
                dir = -1;
                break;
            case 'R':
                std::cout << "Turn right " << t << " steps" << std::endl;
                dir = 1;
                break;
            default:
                std::cerr << "Unknown direction: " << direction << std::endl;
            }
            while (t >= 100) {
                count++;
                t -= 100;
            }

            if (t == 0) {
                continue;
            }

            position += dir * t;
            // if sign changes or position is over 100, 0 has passed
            bool sign = std::signbit(position);
            bool prev_sign = std::signbit(prev_position);

            if ((sign != prev_sign && prev_position != 0) || position > 100) {
                count++;
            }

            if (position)
                while (position < 0) {
                    position += 100;
                }
            position = position % 100;

            if (position == 0 && prev_position != 0) {
                count++;
            }

//            std::cout << "Current position: " << position << std::endl;
            std::cout << std::format("Current position: {}, count: {}", position, count) << std::endl;
            prev_position = position;

            // for (std::size_t i = 0; i < pieces_match.size(); i++) {
            // 	std::ssub_match sub_match = pieces_match[i];
            // 	std::string piece = sub_match.str();
            // 	std::cout << ":" << piece << std::endl;
            // }
        }
    }
    std::cout << "Count: " << count << std::endl;
}

int main(int argc, char *argv[]) {

    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <filename>" << std::endl;
        return 1;
    }
    try {
        std::string content = read_file(argv[1]);
        // process(content);
        process2(content);
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}