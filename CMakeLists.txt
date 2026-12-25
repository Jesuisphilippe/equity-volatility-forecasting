cmake_minimum_required(VERSION 3.16)

project(EquityVolatilityForecasting LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(volatility_engine
    src/main.cpp
    src/MarketData.cpp
    src/Statistics.cpp
    src/VolatilityModels.cpp
)

target_include_directories(volatility_engine PRIVATE include)

enable_testing()

add_executable(test_market_data
    tests/test_market_data.cpp
    src/MarketData.cpp
)

target_include_directories(test_market_data PRIVATE include)

add_test(NAME MarketDataTests COMMAND test_market_data)
add_executable(test_statistics
    tests/test_statistics.cpp
    src/Statistics.cpp
)

target_include_directories(test_statistics PRIVATE include)

add_test(NAME StatisticsTests COMMAND test_statistics)
add_executable(test_volatility_models
    tests/test_volatility_models.cpp
    src/VolatilityModels.cpp
    src/Statistics.cpp
)

target_include_directories(test_volatility_models PRIVATE include)

add_test(NAME VolatilityModelTests COMMAND test_volatility_models)
target_sources(volatility_engine PRIVATE src/Garch.cpp)

add_executable(test_garch
    tests/test_garch.cpp
    src/Garch.cpp
)

target_include_directories(test_garch PRIVATE include)

add_test(NAME GarchTests COMMAND test_garch)
