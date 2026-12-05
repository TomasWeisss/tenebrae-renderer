#include "Paths.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

std::filesystem::path GetExecutableDir()
{
#ifdef _WIN32
    std::wstring buffer(MAX_PATH, L'\0');
    DWORD length;
    // A full buffer means the path was truncated, so grow it and retry
    while ((length = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()))) == buffer.size())
        buffer.resize(buffer.size() * 2);
    buffer.resize(length);
    return std::filesystem::path(buffer).parent_path();
#elif defined(__APPLE__)
    uint32_t size = 0;
    _NSGetExecutablePath(nullptr, &size); // first call reports the required size
    std::string buffer(size, '\0');
    _NSGetExecutablePath(buffer.data(), &size);
    buffer.resize(std::strlen(buffer.c_str()));
    // canonical resolves symlinks and the "/./" segments dyld may leave in
    return std::filesystem::canonical(buffer).parent_path();
#else
    return std::filesystem::canonical("/proc/self/exe").parent_path();
#endif
}

std::filesystem::path GetResourcePath(const std::filesystem::path &path)
{
    // RESOURCES_PATH is absolute in Debug, in which case operator/ discards the executable dir
    static const std::filesystem::path resourcesDir = GetExecutableDir() / RESOURCES_PATH;
    return path.is_relative() ? (resourcesDir / path).lexically_normal() : path;
}
