add_executable(dynamic_structures)

target_sources(dynamic_structures
    PRIVATE
    FILE_SET SOURCES FILES
        main.cpp
        task1.cpp
        task2.cpp
        task3.cpp
        task4.cpp
)

target_link_libraries(dynamic_structures PRIVATE common)

petri_configure_target(dynamic_structures VS_STARTUP)
