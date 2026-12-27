#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include "utils.h"

using std::map, std::string;



int main() {

    map<string, std::vector<int>> zodynas;
    std::ifstream text_file("../text.txt");
    std::ofstream url_file("../url.txt");
    if (!text_file.is_open()) {
        std::cerr << "Error opening the file!\n";
        return 1;
    }

    string line;
    int i = 0;
    while (std::getline(text_file, line)) {
        std::stringstream ss(line);
        string word;
        while (ss >> word) {
            word = clean_word(word);
            if (!word.empty()) {
                if (zodynas.find(word) == zodynas.end()) {
                    zodynas[word] = {1};
                } else {
                    zodynas[word][0]++;
                }
                zodynas[word].push_back(i);
                if (is_url(word)) {
                    url_file << word << std::endl;
                }

            }
        }
        i++;
    }
    for (auto x: zodynas) {
        if (x.second[0] > 1) {
            std::cout << x.first << " seen " << x.second[0]
            << " times. Seen in lines ";
            for (int j = 1; j < x.second.size(); j++) {
                std::cout << x.second[j] << " ";
            }
            std::cout << std::endl;
        }
    }

}