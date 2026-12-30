#include "sdl.hpp"

#include <span>
#include <stdexcept>
#include <string>

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_vulkan.h>
#include <fmt/format.h>

namespace sdl {
Context::Context(const SDL_InitFlags flags) : m_flags(flags) {
    if (!SDL_InitSubSystem(flags)) {
        throw std::runtime_error { fmt::format("Failed to initialize SDL: {}", SDL_GetError()) };
    }
}

Context::~Context() { SDL_QuitSubSystem(m_flags); }

Window::Window(const char* title, int w, int h, SDL_WindowFlags flags)
    : m_handle(SDL_CreateWindow(title, w, h, flags)) {
    if (!m_handle) {
        throw std::runtime_error { fmt::format("Failed to create SDL window: {}", SDL_GetError()) };
    }
}

Window::~Window() { SDL_DestroyWindow(m_handle); }

namespace vulkan {
PFN_vkGetInstanceProcAddr GetInstanceProcAddr() {
    return reinterpret_cast<PFN_vkGetInstanceProcAddr>(SDL_Vulkan_GetVkGetInstanceProcAddr());
}

std::span<const char* const> GetInstanceExtensions() {
    Uint32 cow = 0;
    SDL_Vulkan_GetInstanceExtensions(&cow);
    return { SDL_Vulkan_GetInstanceExtensions(nullptr), cow };
}
}
}
