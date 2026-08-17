#include <iostream>
#include <filesystem>
#include <vector>
#include <unordered_map>
#include <mutex>
#include <thread>
#include <chrono>

#include "include/FileAnalyzer.h"
#include "include/ThreadPool.h"
#include "include/FileHasher.h"
#include "include/Logger.h"

using namespace std;
namespace fs = filesystem;
using namespace chrono;

struct FileResult {
    string fileName;
    FileStats stats;
    string hash;
};

int main(int argc, char* argv[]) {

       string folderPath = "test folder";

    if (argc > 1) {
        folderPath = argv[1];
    }


    cout << "Folder being processed: " << folderPath << "\n";

    FileAnalyzer analyzer;
    FileHasher hasher;
    Logger logger;

    vector<string> files;

    // ----------------------------------------
    // STEP 1: Scan directory
    // ----------------------------------------

    logger.info("Starting file processing system.");

    try {

        for (const auto& entry : fs::directory_iterator(folderPath)) {

            if (entry.is_regular_file()) {
                files.push_back(entry.path().string());
            }
        }

    }
    catch (const fs::filesystem_error& error) {

        logger.error(
            string("Directory scanning failed: ") + error.what()
        );

        return 1;
    }

    if (files.empty()) {

        logger.error("No files found in target directory.");

        return 1;
    }

    unsigned int threadCount = thread::hardware_concurrency();

    if (threadCount == 0) {
        threadCount = 4;
    }

    logger.info(
        "Found " + to_string(files.size()) +
        " files. Starting " +
        to_string(threadCount) +
        " worker threads."
    );

    // ----------------------------------------
    // STEP 2: Multithreaded processing
    // ----------------------------------------

    vector<FileResult> results;
    mutex resultsMutex;

    auto startTime = high_resolution_clock::now();

    {
        ThreadPool pool(threadCount);

        for (const string& filePath : files) {

            pool.enqueue([&, filePath]() {

                try {

                    FileStats stats =
                        analyzer.analyze(filePath);

                    string hash =
                        hasher.calculateHash(filePath);

                    FileResult result;

                    result.fileName =
                        fs::path(filePath).filename().string();

                    result.stats = stats;
                    result.hash = hash;

                    {
                        lock_guard<mutex> lock(resultsMutex);

                        results.push_back(result);
                    }

                }
                catch (const exception& error) {

                    logger.error(
                        "Failed to process " +
                        filePath +
                        ": " +
                        error.what()
                    );
                }
            });
        }
    }

    auto endTime = high_resolution_clock::now();

    long long processingTime =
        duration_cast<milliseconds>(
            endTime - startTime
        ).count();

    // ----------------------------------------
    // STEP 3: Display results
    // ----------------------------------------

    cout << "\n============================================\n";
    cout << "       FILE PROCESSING RESULTS\n";
    cout << "============================================\n\n";

    for (const auto& result : results) {

        cout << "File       : "
             << result.fileName << "\n";

        cout << "Lines      : "
             << result.stats.lines << "\n";

        cout << "Words      : "
             << result.stats.words << "\n";

        cout << "Characters : "
             << result.stats.characters << "\n";

        cout << "Hash       : "
             << result.hash << "\n";

        cout << "--------------------------------------------\n";
    }

    // ----------------------------------------
    // STEP 4: Duplicate detection
    // ----------------------------------------

    unordered_map<string, vector<string>> hashGroups;

    for (const auto& result : results) {

        if (!result.hash.empty()) {
            hashGroups[result.hash]
                .push_back(result.fileName);
        }
    }

    cout << "\n============================================\n";
    cout << "          DUPLICATE FILE REPORT\n";
    cout << "============================================\n\n";

    int duplicateGroups = 0;

    for (const auto& group : hashGroups) {

        if (group.second.size() > 1) {

            duplicateGroups++;

            cout << "Duplicate group:\n";

            for (const string& file : group.second) {
                cout << "  -> " << file << "\n";
            }

            cout << "\n";
        }
    }

    if (duplicateGroups == 0) {
        cout << "No duplicate files found.\n";
    }
    else {
        cout << "Duplicate groups found: "
             << duplicateGroups << "\n";
    }

    // ----------------------------------------
    // STEP 5: Performance summary
    // ----------------------------------------

    cout << "\n============================================\n";
    cout << "          PERFORMANCE SUMMARY\n";
    cout << "============================================\n";

    cout << "Files processed : "
         << results.size() << "\n";

    cout << "Worker threads  : "
         << threadCount << "\n";

    cout << "Processing time : "
         << processingTime << " ms\n";

    logger.info(
        "Processing completed successfully. " +
        to_string(results.size()) +
        " files processed."
    );

    logger.info(
        "Processing time: " +
        to_string(processingTime) +
        " ms."
    );

    cout << "\nAnalysis completed successfully!\n";

    return 0;
}