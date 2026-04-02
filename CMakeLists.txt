cmake_minimum_required(VERSION 3.15)

project(snake_game VERSION 1.0 
        DESCRIPTION "a snake game made with c and csfml"
        LANGUAGES C
)

set(LIBRARY_NAME "${CMAKE_SOURCE_DIR}/CSFML")

set(LIB_PATH "${CMAKE_SOURCE_DIR}/CSFML/lib/gcc")


#add_library(${LIBRARY_NAME})

set (SNAKE_LIB_PATH ${CMAKE_SOURCE_DIR}/snake_lib)

set(SOURCE_FILES 
        ${SNAKE_LIB_PATH}/snake.c
        ${SNAKE_LIB_PATH}/snake_game.c
        ${SNAKE_LIB_PATH}/fruit_manager.c
        ${SNAKE_LIB_PATH}/data_manager.c

)

add_library(snake_lib ${SOURCE_FILES})


target_include_directories(snake_lib PUBLIC "${CMAKE_SOURCE_DIR}/CSFML/include" )

target_link_libraries(snake_lib PUBLIC 
                        ${LIB_PATH}/libcsfml-graphics.a
                        ${LIB_PATH}/libcsfml-window.a
                        ${LIB_PATH}/libcsfml-system.a
)

add_executable(${CMAKE_PROJECT_NAME} main.c)


target_include_directories(${CMAKE_PROJECT_NAME} PUBLIC ${LIBRARY_NAME}/include/)

target_compile_definitions(${CMAKE_PROJECT_NAME} PUBLIC SFML_STATIC)


target_link_libraries(${CMAKE_PROJECT_NAME} PUBLIC 
                        ${LIB_PATH}/libcsfml-graphics.a
                        ${LIB_PATH}/libcsfml-window.a
                        ${LIB_PATH}/libcsfml-system.a
)

target_link_libraries(${CMAKE_PROJECT_NAME} PUBLIC snake_lib)
