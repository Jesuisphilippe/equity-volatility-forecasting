cmake_minimum_required(VERSION 3.16)

project(EquityVolatilityForecasting LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(volatility_engine
    src/main.cpp
    src/MarketData.cpp
)

target_include_directories(volatility_engine PRIVATE include)

enable_testing()

add_executable(test_market_data
    tests/test_market_data.cpp
    src/MarketData.cpp
)

target_include_directories(test_market_data PRIVATE include)

add_test(NAME MarketDataTests COMMAND test_market_data)
