cmake_minimum_required(VERSION 3.16)
project(Aura)

# Set the C++ standard to 17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# On Windows, we want a windowed application, not a console one
if(WIN32)
    set(CMAKE_WINDOWS_KITS_10_SDK_VERSION "10.0.18362.0") # Pin SDK version for consistency
endif()

# --- Add Dependencies ---
# We assume the user has placed the library sources into the /lib directory.
# This modern CMake approach builds the libraries alongside our project.

# Add GLFW for windowing and input
add_subdirectory(lib/glfw)

# Add Dear ImGui for the UI
# The backends are included in the standard ImGui source download.
add_subdirectory(lib/imgui)

# Add SQLiteCpp for database interaction
# We configure it to use its bundled SQLite3 source to avoid system dependency issues.
set(SQLITECPP_INTERNAL_SQLITE ON CACHE BOOL "Use internal sqlite3" FORCE)
add_subdirectory(lib/sqlitecpp)


# --- Find System Libraries ---
# Find OpenGL, which is needed by the ImGui backend for rendering
find_package(OpenGL REQUIRED)

# --- Collect Source Files ---
# Collect all .cpp files from our data repository layer
file(GLOB_RECURSE DATA_REPO_SOURCES "src/data/repo/*.cpp")

# --- Define Executable ---
add_executable(Aura "")

target_sources(Aura PRIVATE
    src/main.cpp
    ${DATA_REPO_SOURCES}
)

# Link our executable against all the libraries it needs
target_link_libraries(Aura PRIVATE
    # Link our dependencies
    imgui               # Dear ImGui library
    glfw                # GLFW library
    SQLiteCpp           # SQLiteCpp library

    # Link system dependencies
    ${OPENGL_LIBRARIES} # OpenGL
)

# --- Include Directories ---
# Add the 'src' directory to the include path so we can use headers like <data/entities/user.h>
target_include_directories(Aura PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# On Windows, create a windowed application (no console popup)
if(WIN32)
    set_target_properties(Aura PROPERTIES WIN32_EXECUTABLE ON)
endif()
