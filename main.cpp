#include <algorithm>
#include <chrono>
#include <ctime>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

struct Entry {
    std::string name;
    uint32_t prio = 1;

    Entry() = delete;

    explicit Entry(const std::string& line) {
        const size_t pos = line.find_last_of(' ');
        if (pos == std::string::npos || pos != line.size() - 2) {
            name = line;
            prio = 1;
            std::cout << "Did not read priority for " << line << ", use default of 1" << std::endl;
        } else {
            name = line.substr(0, pos);
            prio = std::stoi(line.substr(pos + 1, line.size()));
        }
    }
};

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "There is no path to a config file. Use the command like this:\n\t\t authority <PATH TO CONFIG>" << std::endl;
        exit(1);
    }
    if (argc > 2) {
        std::cout << "More than the expected amount of arguments given. Taking " << argv[1] << "as the config path" << std::endl;
    }

    std::string configFile = argv[1];
    std::vector<Entry> entries;

    std::ifstream reader;
    reader.open(configFile, std::ios_base::in);
    if (reader.rdstate() == std::fstream::failbit) {
        std::cerr << "Encountered an error when attempting to read the file. Is the path correct?" << std::endl;
        exit(1);
    }

    std::string tmp;
    while(getline(reader, tmp)) {
        entries.emplace_back(tmp);
        tmp = "";
    }

    reader.close();
    if (reader.rdstate() == std::fstream::failbit) {
        std::cerr << "Encountered an error when attempting to close the file." << std::endl;
        exit(1);
    }

    std::cout << "Read " << entries.size() << " lines" << std::endl;

    if (!entries.empty()) {
        //Produce input vector
        std::vector<std::string> input;
        input.reserve(entries.size());
        for (auto & entry : entries) {
            for (uint32_t rep = 0; rep < entry.prio; rep++) {
                input.push_back(entry.name);
            }
        }

        std::mt19937 rng(std::hash<uint32_t>{}(
            duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count()));
        uint32_t r = rng();
        auto selected = static_cast<uint32_t>((static_cast<uint64_t>(r) * input.size()) >> 32);

        std::ranges::transform(input[selected], input[selected].begin(), [](auto c) {return std::toupper(c);});
        std::cout << "YOU SHOULD DO: \n\n\t\t" << input[selected] << std::endl << std::endl;
    }
}