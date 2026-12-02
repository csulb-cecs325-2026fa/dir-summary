#pragma once

#include <cstddef>
#include <filesystem>
#include <optional>
#include <string>

struct FileSummary {
    std::filesystem::path filePath;
    std::size_t fileSize;
    std::string sha256digest;
};

struct Options {
    std::filesystem::path inputDir;
    std::filesystem::path outputFile;
    std::size_t workers;
};

// Prints a diagnostic and returns nullopt if the command line is invalid.
// Directory validation belongs to the caller.
std::optional<Options> parseArguments(int argc, char *argv[]);

// Reads a regular file in binary mode and returns its SHA-256 digest as 64
// lowercase hex digits. Each call has its own stream and hash state, so workers
// can call it concurrently. Throws std::runtime_error on open/read/hash error.
std::string sha256File(const std::filesystem::path &path);
