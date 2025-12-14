cmake_minimum_required(VERSION 3.20)
project(ActiveFramework C)

# Add the 'include' folder to the path for all sub-projects
include_directories(include)

# Include the sandbox application
add_subdirectory(apps/sandbox)
