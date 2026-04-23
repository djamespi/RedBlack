cmake_minimum_required(VERSION 4.2)
project(RedBlack)

set(CMAKE_CXX_STANDARD 20)

add_executable(RedBlack main.cpp
        node.hpp
        rbtree.h
        bintree.hpp)
