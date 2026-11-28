#pragma once

#include <string>

namespace PathUtils {

/**
 * Resolves a relative asset path (e.g. "assets/fonts/Lexend-Medium.ttf" or
 * "fonts/Lexend-Medium.ttf") against the discovered project/asset root.
 */
std::string resolveAsset(const std::string& relativeAssetPath);

/**
 * Ensures the runtime saves/ directory exists and returns the path to saves_manifest.txt.
 */
std::string getSavesManifestPath();

/**
 * Ensures the runtime saves/ directory exists and returns a sanitized path for a save file.
 */
std::string getSaveFilePath(const std::string& filename);

}  // namespace PathUtils
