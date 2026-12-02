#include "support.h"

#include <array>
#include <cstdint>
#include <fstream>
#include <limits>
#include <stdexcept>

namespace dirsummary {
namespace {

// SHA-256 initial state, constants, and operations from NIST FIPS 180-4.
// https://doi.org/10.6028/NIST.FIPS.180-4
using Word = std::uint32_t;
using State = std::array<Word, 8>;
constexpr std::size_t blockSize = 64;

constexpr State initialState {
    0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
    0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
};

constexpr std::array<Word, 64> roundConstants {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

Word rotateRight(Word value, unsigned int bits) {
    return (value >> bits) | (value << (32 - bits));
}

void compressBlock(State& state, const unsigned char* block) {
    std::array<Word, 64> words {};
    for (std::size_t i = 0; i < 16; ++i) {
        for (std::size_t byte = 0; byte < 4; ++byte) {
            words[i] = (words[i] << 8) | block[4 * i + byte];
        }
    }
    for (std::size_t i = 16; i < words.size(); ++i) {
        const Word x = words[i - 15];
        const Word y = words[i - 2];
        const Word sigma0 = rotateRight(x, 7) ^ rotateRight(x, 18) ^ (x >> 3);
        const Word sigma1 = rotateRight(y, 17) ^ rotateRight(y, 19) ^ (y >> 10);
        words[i] = words[i - 16] + sigma0 + words[i - 7] + sigma1;
    }

    auto [a, b, c, d, e, f, g, h] = state;
    for (std::size_t i = 0; i < words.size(); ++i) {
        const Word sum1 = rotateRight(e, 6) ^ rotateRight(e, 11) ^ rotateRight(e, 25);
        const Word choose = (e & f) ^ (~e & g);
        const Word temp1 = h + sum1 + choose + roundConstants[i] + words[i];
        const Word sum0 = rotateRight(a, 2) ^ rotateRight(a, 13) ^ rotateRight(a, 22);
        const Word majority = (a & b) ^ (a & c) ^ (b & c);
        const Word temp2 = sum0 + majority;

        h = g;
        g = f;
        f = e;
        e = d + temp1;
        d = c;
        c = b;
        b = a;
        a = temp1 + temp2;
    }

    const State working {a, b, c, d, e, f, g, h};
    for (std::size_t i = 0; i < state.size(); ++i) {
        state[i] += working[i];
    }
}

std::string finishHash(State& state, const unsigned char* data,
                       std::size_t remainder, std::uint64_t totalBytes) {
    // Padding takes one or two blocks. Its final 8 bytes hold the bit length.
    std::array<unsigned char, 2 * blockSize> tail {};
    for (std::size_t i = 0; i < remainder; ++i) {
        tail[i] = data[i];
    }
    tail[remainder] = 0x80;
    const std::size_t paddedSize = remainder < 56 ? blockSize : 2 * blockSize;
    const auto bitLength = totalBytes * 8;
    for (std::size_t i = 0; i < 8; ++i) {
        tail[paddedSize - 1 - i] = static_cast<unsigned char>(bitLength >> (8 * i));
    }
    for (std::size_t offset = 0; offset < paddedSize; offset += blockSize) {
        compressBlock(state, tail.data() + offset);
    }

    constexpr char hex[] = "0123456789abcdef";
    std::string result;
    result.reserve(64);
    for (const Word word : state) {
        for (int shift = 28; shift >= 0; shift -= 4) {
            result.push_back(hex[(word >> shift) & 0x0f]);
        }
    }
    return result;
}

} // namespace

std::string sha256File(const std::filesystem::path& path) {
    std::ifstream input {path, std::ios::binary};
    if (!input) {
        throw std::runtime_error("Cannot open input file: " + path.string());
    }

    State state = initialState;
    std::uint64_t totalBytes {};
    constexpr auto maxBytes = std::numeric_limits<std::uint64_t>::max() / 8;
    // Every full read contains a whole number of SHA-256 blocks.
    std::array<unsigned char, 1024 * blockSize> chunk {};
    for (;;) {
        input.read(reinterpret_cast<char*>(chunk.data()),
                   static_cast<std::streamsize>(chunk.size()));
        const auto count = static_cast<std::size_t>(input.gcount());
        if (input.bad() || (input.fail() && !input.eof())) {
            throw std::runtime_error("Cannot read input file: " + path.string());
        }
        if (count > maxBytes - totalBytes) {
            throw std::runtime_error("File is too large for SHA-256: " + path.string());
        }
        totalBytes += count;

        const auto completeBytes = count - count % blockSize;
        for (std::size_t offset = 0; offset < completeBytes; offset += blockSize) {
            compressBlock(state, chunk.data() + offset);
        }
        if (input.eof()) {
            return finishHash(state, chunk.data() + completeBytes,
                              count - completeBytes, totalBytes);
        }
    }
}

} // namespace dirsummary
