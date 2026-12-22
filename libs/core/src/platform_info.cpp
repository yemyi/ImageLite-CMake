#include "imagelite/platform_info.h"

// 平台名称字符串：优先使用构建系统注入的定义，否则按平台宏推导
#ifndef IL_PLATFORM_NAME
    #if defined(IL_PLATFORM_WINDOWS)
        #define IL_PLATFORM_NAME "Windows"
    #elif defined(IL_PLATFORM_MACOS)
        #define IL_PLATFORM_NAME "macOS"
    #elif defined(IL_PLATFORM_LINUX)
        #define IL_PLATFORM_NAME "Linux"
    #else
        #define IL_PLATFORM_NAME "Unknown"
    #endif
#endif

namespace imagelite {

std::string getPlatformName() { return IL_PLATFORM_NAME; }

bool isWindows() {
#ifdef IL_PLATFORM_WINDOWS
    return true;
#else
    return false;
#endif
}

bool isMacOS() {
#ifdef IL_PLATFORM_MACOS
    return true;
#else
    return false;
#endif
}

bool isLinux() {
#ifdef IL_PLATFORM_LINUX
    return true;
#else
    return false;
#endif
}

std::string getPlatformDefaultImagePath() {
#ifdef IL_PLATFORM_WINDOWS
    return "C:\\Users\\Public\\Pictures\\Sample.jpg";
#elif defined(IL_PLATFORM_MACOS)
    return "/Users/Shared/Sample.jpg";
#elif defined(IL_PLATFORM_LINUX)
    return "/usr/share/backgrounds/sample.jpg";
#else
    return "sample.jpg";
#endif
}

} // namespace imagelite