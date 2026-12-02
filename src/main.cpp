#include "support.h"

#include <filesystem>
#include <iostream>
#include <mutex>
#include <vector>

bool byFilePath(const FileSummary& a, const FileSummary& b) {
    return a.filePath < b.filePath;
}

std::vector<std::filesystem::path> findFiles(const std::filesystem::path& inputDir) {
    // TODO: use a recursive_directory_iterator to examine all the files in the inputdir.
    // For all that are not symbolic link files, add them to a vector to return from the function.
    // HINT: if you have a std::filesystem::filePath object, you can determine
    // if it's a symbolic link with "fs::is_regular_file(fileObject.symlink_status())"

    std::vector<std::filesystem::path> files;
    return files;
}

void workerThread(const std::vector<std::filesystem::path>* paths,
                std::vector<FileSummary>* results,
                std::size_t* nextFile,
                std::mutex* nextFileMutex) {
    // The worker thread loops forever, or until the nextFile counter reaches
    // the length of the paths vector.
    // In each iteration of the loop, the thread acquires the lock on the nextFile
    // counter. If the counter has reached the length of the paths vector, the thread
    // is finished and returns. Otherwise, it copies the current value of the counter,
    // increments the counter, and then releases the lock.

    // Retrieve the file path at the copied index and pass it to sha256File().
    // Store a FileSummary with the full path, file size, and digest in the
    // results vector at that same index. Each worker writes its own claimed slot.
}

int main(int argc, char* argv[]) {
    // Parse the command line arguments.
    auto options {parseArguments(argc, argv)};
    if (!options) {
        return 1;
    }

    std::vector<std::filesystem::path> paths {findFiles(options->inputDir)};

    // A shared counter identifying the next file that should be processed by a worker
    // thread. A thread must lock the counter before accessing or incrementing it.
    std::size_t nextFile {0};

    // A mutual exclusion lock for exclusive access to the nextFile counter.
    // A thread must acquire a lock_guard on this mutex before accessing the counter.
    std::mutex nextFileMutex;

    // TODO: Size the results vector to paths.size() before starting the threads.
    // TODO: create threads to run the workerThread function, according to
    // the number specified in options->workers. Pass the paths vector,
    // the results vector, the nextFile counter, and the mutex to the thread.

    // TODO: *after* creating the threads, join() with each of them. You
    // may need to store them in a vector in order to do this.



    // TODO: After joining the threads, write the tab-separated summary to
    // options->outputFile. Compute paths relative to inputDir when writing
    // the rows. The FileSummary objects hold the full paths.
    // For example, if inputDir is "/usr/bin", and you discovered a file
    // "/usr/bin/clang++", then the relative path of the file is "clang++".
    // HINT: the std::filesystem::path class has a method lexically_relative(dir),
    // which returns the "relative" portion of the path compared to the provided
    // "dir" variable.
    // So if the variable "f" represents "/usr/bin/clang++", then
    // f.lexically_relative(inputDir)
    // will return a new path of "clang++".




    return 0;
}
