cmake_minimum_required(VERSION 3.20)

project(FrontolDriver)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# CPR
FetchContent_Declare(
        cpr
        GIT_REPOSITORY https://github.com/libcpr/cpr.git
        GIT_TAG 1.11.2
)

# JSON
FetchContent_Declare(
        json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG v3.12.0
)

FetchContent_MakeAvailable(cpr json)

add_executable(FrontolDriver
        src/main.cpp
        src/network/HttpClient.cpp
        src/network/PaymentApi.cpp
        src/service/PaymentService.cpp
        src/driver/Driver.cpp
        src/adb/AdbManager.cpp
)

target_link_libraries(FrontolDriver PRIVATE
        cpr::cpr
        nlohmann_json::nlohmann_json
)