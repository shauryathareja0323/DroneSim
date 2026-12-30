
cmake_minimum_required(VERSION 3.20)

project(DroneSim)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(glm CONFIG REQUIRED)

add_executable(DroneSim
    src/main.cpp
    src/physics/RigidBody.cpp
    src/physics/PhysicsWorld.cpp
)

target_include_directories(DroneSim PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(DroneSim PRIVATE
    glm::glm
)
