#include "utils/path_utils.h"

#include <filesystem>
#include <system_error>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace fs = std::filesystem;

namespace {

fs::path getExecutableDirectory() {
#ifdef _WIN32
    std::vector<wchar_t> buffer(MAX_PATH, L'\0');
    while (true) {
        DWORD len = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
        if (len == 0) {
            return fs::current_path();
        }
        if (len < buffer.size()) {
            return fs::path(std::wstring(buffer.data(), len)).parent_path();
        }
        buffer.resize(buffer.size() * 2, L'\0');
    }
#else
    std::error_code ec;
    fs::path exePath = fs::read_symlink("/proc/self/exe", ec);
    if (!ec && !exePath.empty()) {
        return exePath.parent_path();
    }
    return fs::current_path(ec);
#endif
}

const fs::path& getProjectRoot() {
    static const fs::path cachedRoot = []() -> fs::path {
        std::error_code ec;
        const fs::path cwd = fs::current_path(ec);
        const fs::path exeDir = getExecutableDirectory();

        std::vector<fs::path> candidates;
        if (!cwd.empty()) {
            candidates.push_back(cwd);
        }
        if (!exeDir.empty()) {
            candidates.push_back(exeDir);
            candidates.push_back(exeDir / "..");
            candidates.push_back(exeDir / ".." / "..");
            candidates.push_back(exeDir / ".." / ".." / "..");
        }

        for (const fs::path& candidate : candidates) {
            fs::path normalized = candidate.lexically_normal();
            if (fs::exists(normalized / "assets" / "logo.png", ec)) {
                return normalized;
            }
            if (fs::exists(normalized / "co_caro" / "assets" / "logo.png", ec)) {
                return (normalized / "co_caro").lexically_normal();
            }
        }

        return cwd.empty() ? exeDir : cwd;
    }();
    return cachedRoot;
}

fs::path getSavesDirectory() {
    std::error_code ec;
    fs::path savesDir = getProjectRoot() / "saves";
    fs::create_directories(savesDir, ec);
    return savesDir;
}

}  // namespace

namespace PathUtils {

std::string resolveAsset(const std::string& relativeAssetPath) {
    fs::path relPath(relativeAssetPath);
    auto it = relPath.begin();
    if (it != relPath.end() && *it == "assets") {
        fs::path stripped;
        ++it;
        for (; it != relPath.end(); ++it) {
            stripped /= *it;
        }
        relPath = stripped;
    }

    return (getProjectRoot() / "assets" / relPath).lexically_normal().string();
}

std::string getSavesManifestPath() {
    return (getSavesDirectory() / "saves_manifest.txt").lexically_normal().string();
}

std::string getSaveFilePath(const std::string& filename) {
    fs::path safeName = fs::path(filename).filename();
    return (getSavesDirectory() / safeName).lexically_normal().string();
}

}  // namespace PathUtils
