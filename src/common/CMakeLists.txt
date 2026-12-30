add_library(common STATIC)
add_library(petri::common ALIAS common)

target_sources(common
    PUBLIC
    FILE_SET HEADERS FILES
        petri/logging.hpp
    PRIVATE
    FILE_SET SOURCES FILES
        logging.cpp
)

target_link_libraries(common
    PRIVATE petri::options
    PUBLIC fmt::fmt
)
