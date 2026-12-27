#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>
#include "utils.h"

using std::map, std::string;



int main() {


    std::map<std::string, WordInfo> zodynas;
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
                    zodynas[word].count++;
                }
                zodynas[word].lines.insert(i);
                if (is_url(word)) {
                    url_file << word << "\n";
                }

            }
        }
        i++;
    }
    print_table("../result.txt", zodynas);

}