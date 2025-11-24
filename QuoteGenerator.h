//
// Created by Daria on 24.11.2025.
//
#pragma once
#include <string>
#include <vector>
#include <random>

class QuoteGenerator {
public:
    static std::string get();

private:
    static const std::vector<std::string> quotes;
};
