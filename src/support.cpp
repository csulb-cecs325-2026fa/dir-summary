#include "support.h"

#include <charconv>
#include <iostream>
#include <string_view>
#include <system_error>


std::optional<Options> parseArguments(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: dirsummary INPUT_DIR OUTPUT_FILE WORKER_COUNT\n";
        return std::nullopt;
    }

    const std::string_view workerText {argv[3]};
    const char* end = workerText.data() + workerText.size();
    std::size_t workers {};
    const auto parsed = std::from_chars(workerText.data(), end, workers);
    if (parsed.ec != std::errc {} || parsed.ptr != end || workers == 0) {
        std::cerr << "WORKER_COUNT must be a positive integer in range.\n";
        return std::nullopt;
    }

    return Options {argv[1], argv[2], workers};
}

