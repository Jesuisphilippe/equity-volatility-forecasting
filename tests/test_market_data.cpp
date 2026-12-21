#include "MarketData.hpp"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

void check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void writeCSV(const std::string& content) {
    std::ofstream file("test_prices.csv");

    if (!file) {
        throw std::runtime_error("Cannot create test CSV");
    }

    file << content;
}

void expectLoadFailure(const std::string& filename) {
    MarketData data;

    try {
        data.loadCSV(filename);
    } catch (const std::exception&) {
        return;
    }

    throw std::runtime_error("Expected loading to fail");
}

void testLoadCSV() {
    writeCSV(
        "Date,Close\n"
        "2025-01-02,100\n"
        "2025-01-03,105\n"
        "2025-01-06,102\n"
    );

    MarketData data;
    data.loadCSV("test_prices.csv");

    check(data.getPrices().size() == 3, "Wrong price count");
    check(data.getDates().size() == 3, "Wrong date count");
    check(data.getPrices()[0] == 100.0, "Wrong first price");
    check(data.getDates()[0] == "2025-01-02", "Wrong date");
}

void testLogReturns() {
    writeCSV(
        "Date,Close\n"
        "2025-01-02,100\n"
        "2025-01-03,105\n"
        "2025-01-06,102\n"
    );

    MarketData data;
    data.loadCSV("test_prices.csv");

    auto returns = data.computeLogReturns();

    check(returns.size() == 2, "Wrong return count");

    check(
        std::abs(returns[0] - std::log(1.05)) < 1e-10,
        "Wrong first log return"
    );

    check(
        std::abs(returns[1] - std::log(102.0 / 105.0)) < 1e-10,
        "Wrong second log return"
    );
}

void testConstantPrices() {
    writeCSV(
        "Date,Close\n"
        "2025-01-02,100\n"
        "2025-01-03,100\n"
        "2025-01-06,100\n"
    );

    MarketData data;
    data.loadCSV("test_prices.csv");

    for (double r : data.computeLogReturns()) {
        check(std::abs(r) < 1e-10, "Expected zero return");
    }
}

void testInvalidPrices() {
    writeCSV(
        "Date,Close\n"
        "2025-01-02,100\n"
        "2025-01-03,0\n"
    );

    expectLoadFailure("test_prices.csv");

    writeCSV(
        "Date,Close\n"
        "2025-01-02,100\n"
        "2025-01-03,-10\n"
    );

    expectLoadFailure("test_prices.csv");
}

void testInvalidDates() {
    writeCSV(
        "Date,Close\n"
        "2025-01-02,100\n"
        "2025-01-02,105\n"
    );

    expectLoadFailure("test_prices.csv");

    writeCSV(
        "Date,Close\n"
        "2025-01-03,100\n"
        "2025-01-02,105\n"
    );

    expectLoadFailure("test_prices.csv");
}

void testInsufficientData() {
    writeCSV(
        "Date,Close\n"
        "2025-01-02,100\n"
    );

    expectLoadFailure("test_prices.csv");
}

void testMissingFile() {
    expectLoadFailure("nonexistent_test_file.csv");
}

int main() {
    try {
        testLoadCSV();
        testLogReturns();
        testConstantPrices();
        testInvalidPrices();
        testInvalidDates();
        testInsufficientData();
        testMissingFile();

        std::filesystem::remove("test_prices.csv");

        std::cout << "All MarketData tests passed.\n";
        return 0;

    } catch (const std::exception& e) {
        std::filesystem::remove("test_prices.csv");

        std::cerr << "Test failed: " << e.what() << '\n';
        return 1;
    }
}
