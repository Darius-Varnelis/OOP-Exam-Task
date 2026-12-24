#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using std::map, std::string;


int main() {
    const string punct = ".,!?;:/-&\"'()[]{}–";
    map<string, std::vector<int>> zodynas;
    std::ifstream text_file("text.txt");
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
            while (!word.empty() && punct.find(word.back()) != string::npos) {
                word.pop_back();
            }
            while (!word.empty() && punct.find(word.front()) != string::npos) {
                word.erase(0,1);
            }
            if (!word.empty()) {
                if (zodynas.find(word) == zodynas.end()) {
                    zodynas[word] = {1};
                } else {
                    zodynas[word][0]++;
                }
                zodynas[word].push_back(i);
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