#include "io/FileSystem.h"
#include "config.h"
#if defined _WIN32
#include <windows.h>
#elif defined (__APPLE__)
#include <mach-o/dyld.h>
#elif defined (__linux__)
#include <unistd.h>
#include <limits.h>
#endif
#include<fstream>
namespace my_eng {
    // Returns the folder containing the running executable (with trailing separator),
    // used as the base path for loading assets regardless of the working directory.
    std::filesystem::path FileSystem::GetExecFolder() const {
#if defined(_WIN32)
        // Write the full .exe path into a wide-char buffer (NULL = this process).
        wchar_t buf[MAX_PATH];
        GetModuleFileNameW(NULL, buf, MAX_PATH);
        // Path is already absolute; drop the exe name to keep the folder.
        return std::filesystem::path(buf).remove_filename();
#elif defined(__APPLE__)
        // First call gets the required buffer size, second call fills it.
        uint32_t size = 0;
        _NSGetExecutablePath(nullptr, &size);
        std::string tmp(size, '\0');
        _NSGetExecutablePath(tmp.data(), &size);
        // c_str() stops at the null terminator; weakly_canonical resolves "..", "." and symlinks.
        return std::filesystem::weakly_canonical(std::filesystem::path(tmp.c_str())).remove_filename();
#elif defined(__linux__)
        // /proc/self/exe is a symlink to the running binary; follow it and clean the path.
        return std::filesystem::weakly_canonical(std::filesystem::read_symlink("/proc/self/exe")).remove_filename();
#else
        // Unknown platform: fall back to the working directory (less reliable).
        return std::filesystem::current_path();
#endif
    }
	std::filesystem::path FileSystem::GetAssetsFolder() const {
#if defined (ASSETS_ROOT)
        auto path = std::filesystem::path(std::string(ASSETS_ROOT));
        if (std::filesystem::exists(path)) {
            return path;
        }
#endif

        return std::filesystem::weakly_canonical(GetExecFolder() / "assets");
	}

    std::vector<char> FileSystem::LoadFile(const std::filesystem::path& path) {
        //Open the file for reading, without translation, at the end of the file
        std::ifstream file(path, std::ios::binary | std::ios::ate);
        if (!file.is_open()) {
            return {};
        }
        //Tellg gets size from start to cur pos in bytes, and were at the end, so we just get the size of the file
        auto size = file.tellg();
        //Go back to the start
        file.seekg(0);
        std::vector<char> buffer(size);
        //Read the file into the buffer, return an empty vector if the read fails
        if (!file.read(buffer.data(), size)) {
            return {};
        }
        return buffer;
    }
    //Function that simply calls the loadFile function with a spesfic asset in mind
    std::vector<char> FileSystem::LoadAssetFile(const std::string& relativePath) {
        return LoadFile(GetAssetsFolder() / relativePath);
    }
    //Get asset file as a string, for shader loading
    std::string FileSystem::LoadAssetFileText(const std::string& relativePath) {
        auto buf = LoadAssetFile(relativePath);
        return std::string(buf.begin(), buf.end());
    }




}