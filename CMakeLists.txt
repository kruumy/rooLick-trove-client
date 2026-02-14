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

# libmem
FetchContent_Declare(libmem-config URL "https://raw.githubusercontent.com/rdbo/libmem/config-v1/libmem-config.cmake" DOWNLOAD_NO_EXTRACT TRUE)
FetchContent_MakeAvailable(libmem-config)
set(CMAKE_PREFIX_PATH "${libmem-config_SOURCE_DIR}" "${CMAKE_PREFIX_PATH}")
set(LIBMEM_DOWNLOAD_VERSION "5.1.5")
if (CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(LIBMEM_DOWNLOAD_TARGET "i686-windows-msvc-static-md")
elseif (CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(LIBMEM_DOWNLOAD_TARGET "x86_64-windows-msvc-shared-md")
endif()
find_package(libmem CONFIG REQUIRED)
target_link_libraries(${PROJECT_NAME}  PRIVATE libmem::libmem user32 psapi ntdll shell32)

# imgui
add_library(imgui INTERFACE)
target_include_directories(imgui INTERFACE external/reshade/deps/imgui)
target_link_libraries(${PROJECT_NAME} PRIVATE imgui)

# reshade
add_library(reshade INTERFACE)
target_include_directories(reshade INTERFACE external/reshade/include)
target_link_libraries(${PROJECT_NAME} PRIVATE reshade)