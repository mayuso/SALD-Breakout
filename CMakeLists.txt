# Projects Settings
cmake_minimum_required(VERSION 4.2)
project(sald-breakout)

# `cmake --install` goes to release/ unless a prefix is given (--prefix <dir>)
if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "${PROJECT_SOURCE_DIR}/release" CACHE PATH "Install directory" FORCE)
endif()

add_executable(${PROJECT_NAME})

target_sources(${PROJECT_NAME}
    PRIVATE
    src/main.cpp
    src/BallObject.cpp
    src/GameLayer.cpp
    src/GameLevel.cpp
    src/GameObject.cpp
)

# Engine sources: the vendor/sald submodule unless SALD_SOURCE_DIR points elsewhere
# (build_all passes the workspace's ../SALD checkout)
set(SALD_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendor/sald" CACHE PATH "SALD engine source directory")
# A 2D game: without SALD's 3D library, and so without building assimp
set(SALD_BUILD_3D OFF)
add_subdirectory(${SALD_SOURCE_DIR} ${CMAKE_BINARY_DIR}/sald)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)

target_link_libraries(${PROJECT_NAME} PRIVATE sald)

# The game loads its assets from the asset root, the executable's folder by
# default (Sald::AssetManager): copy them there so the build tree runs as is,
# from any working directory
foreach(ASSET_DIR Textures Levels)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
            ${CMAKE_CURRENT_SOURCE_DIR}/src/${ASSET_DIR}
            $<TARGET_FILE_DIR:${PROJECT_NAME}>/${ASSET_DIR}
    )
endforeach()

install(TARGETS ${PROJECT_NAME}
    DESTINATION .
)

install(DIRECTORY src/Textures src/Levels
    DESTINATION .
)
