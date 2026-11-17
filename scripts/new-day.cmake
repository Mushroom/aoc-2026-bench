if(NOT DEFINED AOC_DAY OR NOT "${AOC_DAY}" MATCHES "^[0-9]+$")
    message(FATAL_ERROR "AOC_DAY must be a day number from 1 to 25.")
endif()

string(REGEX REPLACE "^0+" "" AOC_DAY "${AOC_DAY}")
if("${AOC_DAY}" STREQUAL "")
    set(AOC_DAY "0")
endif()

if(AOC_DAY LESS 1 OR AOC_DAY GREATER 25)
    message(FATAL_ERROR "AOC_DAY must be a day number from 1 to 25.")
endif()

if(NOT DEFINED SOURCE_DIR OR NOT IS_DIRECTORY "${SOURCE_DIR}")
    message(FATAL_ERROR "SOURCE_DIR must point to the repository root.")
endif()

if(NOT DEFINED DATA_DIR OR NOT IS_DIRECTORY "${DATA_DIR}")
    message(FATAL_ERROR "DATA_DIR must point to the initialized AoC data submodule.")
endif()

set(day_source_dir "${SOURCE_DIR}/${AOC_DAY}")
set(day_data_dir "${DATA_DIR}/${AOC_DAY}")
set(template_file "${CMAKE_CURRENT_LIST_DIR}/../template/main.cpp")

if(EXISTS "${day_source_dir}" OR EXISTS "${day_data_dir}")
    message(FATAL_ERROR "Day ${AOC_DAY} already exists in the source or data directory; refusing to overwrite it.")
endif()

if(NOT EXISTS "${template_file}")
    message(FATAL_ERROR "Day template not found: ${template_file}")
endif()

file(MAKE_DIRECTORY "${day_source_dir}" "${day_data_dir}")
file(COPY "${template_file}" DESTINATION "${day_source_dir}")
file(TOUCH "${day_data_dir}/input.txt" "${day_data_dir}/answers.txt")

message(STATUS "Created day ${AOC_DAY}. Add the puzzle input to ${day_data_dir}/input.txt and expected answers to ${day_data_dir}/answers.txt.")
