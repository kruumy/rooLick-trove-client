cmake_minimum_required(VERSION 3.16)

project(rooLick-Trove-Client LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(${PROJECT_NAME} SHARED
    # @glob("src/**/*.{cpp,c}")
    "src/dllmain.cpp"
    # @end
)

if (CMAKE_SIZEOF_VOID_P EQUAL 4)
    set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".addon32")
elseif (CMAKE_SIZEOF_VOID_P EQUAL 8)
    set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".addon64")
endif()

include(FetchContent)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# kananlib
set(KANANLIB_FETCH_BDDISASM ON)
set(KANANLIB_FETCH_SPDLOG ON)
FetchContent_Declare(
  kananlib
  GIT_REPOSITORY https://github.com/cursey/kananlib.git
  GIT_TAG main
)
FetchContent_MakeAvailable(kananlib)
target_link_libraries(${PROJECT_NAME} PRIVATE kananlib)

# imgui
add_library(imgui INTERFACE)
target_include_directories(imgui INTERFACE external/reshade/deps/imgui)
target_link_libraries(${PROJECT_NAME} PRIVATE imgui)

# reshade
add_library(reshade INTERFACE)
target_include_directories(reshade INTERFACE external/reshade/include)
target_link_libraries(${PROJECT_NAME} PRIVATE reshade)