cmake_minimum_required(VERSION 3.24)
project(WorldNavigation LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
    GIT_SHALLOW TRUE)

FetchContent_Declare(glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
    GIT_SHALLOW TRUE)

FetchContent_Declare(stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG master
    GIT_SHALLOW TRUE)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)
set(ASSIMP_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
set(ASSIMP_NO_EXPORT ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_OBJ_IMPORTER ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_FBX_IMPORTER ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_GLTF_IMPORTER ON CACHE BOOL "" FORCE)
FetchContent_Declare(assimp
    GIT_REPOSITORY https://github.com/assimp/assimp.git
    GIT_TAG v5.4.3
    GIT_SHALLOW TRUE)

FetchContent_Declare(miniaudio
    GIT_REPOSITORY https://github.com/mackron/miniaudio.git
    GIT_TAG 0.11.21
    GIT_SHALLOW TRUE
    SOURCE_SUBDIR header-only)

FetchContent_MakeAvailable(glfw glm stb assimp miniaudio)

add_library(glad STATIC external/glad/src/glad.c "src/interaction/InteractiveObject.h" "src/interaction/InteractiveObject.cpp" "src/interaction/InteractionManager.h" "src/interaction/InteractionManager.cpp" "src/scene/Scene2Room.h" "src/scene/Scene2Room.cpp" "src/scene/SceneManager.cpp" "src/horror/HorrorMode.h" "src/horror/HorrorMode.cpp")
target_include_directories(glad PUBLIC external/glad/include)

file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(WorldNavigation ${GAME_SOURCES} "src/interaction/InteractiveObject.h" "src/interaction/InteractiveObject.cpp" "src/interaction/InteractionManager.h" "src/interaction/InteractionManager.cpp" "src/scene/Scene2Room.h" "src/scene/Scene2Room.cpp" "src/scene/SceneManager.cpp" "src/horror/HorrorMode.h" "src/horror/HorrorMode.cpp")
target_include_directories(WorldNavigation PRIVATE src ${stb_SOURCE_DIR} ${miniaudio_SOURCE_DIR})
target_link_libraries(WorldNavigation PRIVATE glad glfw glm::glm assimp)
target_compile_definitions(WorldNavigation PRIVATE PROJECT_ROOT="${CMAKE_SOURCE_DIR}")
