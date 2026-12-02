dirsummary starter

Build on Linux or WSL with a C++17 compiler and CMake 3.22 or newer.
The SHA-256 helper is included and requires no extra libraries.
On Windows with CLion, select your WSL toolchain.

    cmake -S . -B build
    cmake --build build

Start in src/main.cpp. The provided helper interfaces are documented in
include/support.h. The starter builds, validates the command line, and
then reports that the assignment is incomplete.

In main, collect the file paths before starting the workers. After claiming
a path and releasing the lock, a worker calls dirsummary::sha256File(path).
This helper reads and hashes one file a chunk at a time and returns the
digest string. Use std::filesystem::file_size(path) for the manifest's size
column. Assume the input tree stays unchanged during the run. Catch file
and hashing errors inside the worker and report them to main through your
results. Join the workers before checking their results and writing the
manifest.

Once your implementation is ready, run from the project directory:

    mkdir -p results
    ./build/dirsummary sample results/one.tsv 1
    ./build/dirsummary sample results/three.tsv 3
    diff -u expected/manifest.tsv results/one.tsv
    diff -u expected/manifest.tsv results/three.tsv
    ./build/dirsummary does-not-exist results/missing.tsv 2

Both diffs should print nothing. The last command should print an error and
return a nonzero status. The sample includes a nested path with a space, an
empty file, an extensionless file, and a binary file. The expected manifest
is outside the sample input so it is never included among the sample files.
