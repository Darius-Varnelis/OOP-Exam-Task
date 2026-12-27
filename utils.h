//
// Created by darc on 27/12/2026.
//

#ifndef OOP_EXAM_TASK_UTILS_H
#define OOP_EXAM_TASK_UTILS_H
#include <map>
#include <set>
#include <string>

bool is_url(const std::string& word);

std::string clean_word(std::string& word);

struct WordInfo {
    int count = 0;
    std::set<int> lines;
};

void print_table(const std::string& filename, const std::map<std::string, WordInfo>& zodynas);
#endif //OOP_EXAM_TASK_UTILS_H