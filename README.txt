dirsummary starter

Build on Linux or WSL with a C++17 compiler and CMake 3.22 or newer.
The SHA-256 helper is included and requires no extra libraries.
On Windows with CLion, select your WSL toolchain.

    cmake -S . -B build
    cmake --build build

The starter handles command-line argument parsing. Complete the TODOs in
src/main.cpp to produce the report. See include/support.h for the provided
types and helper functions.

In main, collect the file paths before starting the workers. After claiming
a path and releasing the lock, a worker calls sha256File(path).
This helper reads and hashes one file a chunk at a time and returns the
digest string. Use std::filesystem::file_size(path) for the manifest's size
column. Assume the input tree stays unchanged during the run. Join all
workers before reading their results and writing the manifest.

Once your implementation is ready, run from the project directory:

    mkdir -p results
    ./build/dirsummary sample results/one.tsv 1
    ./build/dirsummary sample results/three.tsv 3
    diff -u expected/manifest.tsv results/one.tsv
    diff -u expected/manifest.tsv results/three.tsv

Both diffs should print nothing. The sample includes a nested path with a
space, an empty file, an extensionless file, and a binary file. The expected
manifest is outside the sample input directory.
