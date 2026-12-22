#pragma once
#include <string>

// 若构建系统未显式指定，则依据编译器预定义宏推导平台标识
#if !defined(IL_PLATFORM_WINDOWS) && !defined(IL_PLATFORM_MACOS) && !defined(IL_PLATFORM_LINUX)
    #if defined(_WIN32) || defined(_WIN64)
        #define IL_PLATFORM_WINDOWS 1
    #elif defined(__APPLE__)
        #define IL_PLATFORM_MACOS 1
    #elif defined(__linux__)
        #define IL_PLATFORM_LINUX 1
    #endif
#endif

namespace imagelite {

// Get the name of the platform we're running on
std::string getPlatformName();

// Check if running on a specific platform
bool isWindows();
bool isMacOS();
bool isLinux();

// Get platform-specific image path
std::string getPlatformDefaultImagePath();

} // namespace imagelite