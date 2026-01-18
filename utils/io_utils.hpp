#pragma once

#include "includes.hpp"

std::string readFileToString(const std::string& filepath, bool includeNewlines=false) {
    std::ifstream file(filepath);
    if (!file) {
        throw std::runtime_error("Failed to open file");
    }

    std::ostringstream ss;
    if (includeNewlines) {
        ss << file.rdbuf();
        return ss.str();
    }

    std::string line;
    while (std::getline(file, line)) {
        ss << line; 
    }

    return ss.str();
}

std::vector<std::string> readFileToLines(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file) {
        throw std::runtime_error("Failed to open file");
    }

    std::vector<std::string> out;

    std::ostringstream ss;
    std::string line;
    while (std::getline(file, line)) {
        out.push_back(line); 
    }

    return out;
}