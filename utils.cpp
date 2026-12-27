//
// Created by darc on 27/12/2026.
//

#include "utils.h"

#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_set>
#include<fstream>
#include <cctype>
#include <iomanip>
#include <map>
using std::string;

std::unordered_set<std::string> load_tlds(const std::string& filename) {
    std::unordered_set<std::string> tlds;
    tlds.reserve(1500);

    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Error: Could not open " << filename << '\n';
        return tlds;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        if (line.back() == '\r') line.pop_back();

        std::transform(line.begin(), line.end(), line.begin(),
                       [](unsigned char c) { return std::tolower(c); });

        tlds.insert(std::move(line));
    }
    return tlds;
}

bool is_url(const std::string& word) {
    if (word.rfind("http://", 0) == 0 ||
        word.rfind("https://", 0) == 0 ||
        word.rfind("www.", 0) == 0) {
        return true;
        }

    static const std::unordered_set<std::string> tlds = load_tlds("../iana_tld_list.txt");

    size_t dot_pos = word.find_last_of('.');
    if (dot_pos != std::string::npos && dot_pos > 0 && dot_pos < word.size() - 1) {
        std::string tld = word.substr(dot_pos + 1);
        size_t slash_pos = tld.find('/');
        if (slash_pos != std::string::npos) {
            tld = tld.substr(0, slash_pos);
        }
        return tlds.count(tld) > 0;
    }
    return false;
}


string clean_word(std::string& word) {
    const std::string punct = ".,!?;:/-&\"'()[]{}#";
    while (!word.empty() && punct.find(word.back()) != string::npos) {
        word.pop_back();
    }
    while (!word.empty() && punct.find(word.front()) != string::npos) {
        word.erase(0,1);
    }
    std::transform(word.begin(), word.end(), word.begin(),
                       [](unsigned char c) { return std::tolower(c); });
    return word;
}
void print_table(const std::string& filename, const std::map<std::string, WordInfo>& zodynas) {
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Error: Could not open " << filename << " for writing.\n";
        return;
    }

    out << std::left
        << std::setw(25) << "Word"
        << std::setw(10) << "Count"
        << "Lines\n";
    out << std::string(60, '-') << '\n';

    for (const auto& [word, info] : zodynas) {
        if (info.count > 1) {
            out << std::left
                << std::setw(25) << word
                << std::setw(10) << info.count;

            bool first = true;
            for (int line : info.lines) {
                if (!first) out << ", ";
                out << line;
                first = false;
            }
            out << '\n';
        }
    }
}