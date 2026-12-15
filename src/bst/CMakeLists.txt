add_executable(bst)

target_sources(bst
    PRIVATE
    FILE_SET SOURCES FILES
        main.cpp
        task1.cpp
)

target_link_libraries(bst PRIVATE common)

petri_configure_target(bst VS_STARTUP)
