add_library(body_core STATIC
        src/world.cpp
        include/lab3/body/sphere.hpp
        include/lab3/body/box.hpp
        include/lab3/body/cylinder.hpp
        include/lab3/body/world.hpp
        src/sphere.cpp
        src/cylinder.cpp
        src/box.cpp
        src/world.cpp

)

target_link_libraries(body_core PRIVATE project_warnings)
if (TARGET project_sanitizers)
        target_link_libraries(body_core PRIVATE project_sanitizers)
endif ()

target_include_directories(body_core
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

