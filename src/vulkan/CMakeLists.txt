add_executable(vulkan)

target_sources(vulkan
    PRIVATE
    FILE_SET HEADERS FILES
        sdl.hpp
    FILE_SET SOURCES FILES
        main.cpp
        sdl.cpp
)

target_link_libraries(vulkan PRIVATE
    petri::options
    petri::common
    SDL3::SDL3
    glm::glm
    Vulkan::Headers
    vk-bootstrap::vk-bootstrap
    VulkanMemoryAllocator-Hpp::VulkanMemoryAllocator-Hpp
)

if(WIN32)
    if(MINGW)
        target_sources(vulkan PRIVATE "${PROJECT_SOURCE_DIR}/cmake/win32.rc")
    else()
        target_sources(vulkan PRIVATE "${PROJECT_SOURCE_DIR}/cmake/win32.manifest")
    endif()

    target_link_libraries(vulkan PRIVATE comctl32)
endif()

petri_copy_runtime_dlls(vulkan)
