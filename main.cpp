#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

using std::map, std::string;


int main() {
    const string punct = ".,!?;:/-&\"'()[]{}–";
    map<string, int> zodynas;
    std::ifstream text_file("text.txt");
    if (!text_file.is_open()) {
        std::cerr << "Error opening the file!\n";
        return 1;
    }

    string line;
    while (std::getline(text_file, line)) {
        std::stringstream ss(line);
        string word;
        while (ss >> word) {
            while (!word.empty() && punct.find(word.back()) != string::npos) {
                word.pop_back();
            }
            while (!word.empty() && punct.find(word.front()) != string::npos) {
                word.erase(0,1);
            }
            if (!word.empty()) {
                if (zodynas.find(word) == zodynas.end()) {
                    zodynas[word] = 1;
                } else {
                    zodynas[word]++;
                }
            }
        }
    }
    for (auto x: zodynas) {
        if (x.second > 1) {
            std::cout << x.first << " " << x.second
            << std::endl;
        }
    }
}