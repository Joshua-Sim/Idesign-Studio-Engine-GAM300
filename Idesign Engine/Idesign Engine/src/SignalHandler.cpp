/**
 * @file SignalHandler.cpp
 * @brief Checks for signala sent by the system if there were any faults (eg. Segfauult).
 *
 * Prints out the backtrace for tracking of errors, from HU_Backtrace, and can allow logging of errors.
 *
 * Author: Jarren (100%)
*/

#include "pch.h"
#include "SignalHandler.h"
#include "EngineConfig.h"
#include <ctime>
#include <iostream>
#include <csignal>
#include <cstdlib>
#include <sstream>
#include <fstream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>

#ifdef _WIN32
#include <windows.h>
typedef DWORD pid_t; // On Windows, use DWORD for pid_t
#define getpid() GetCurrentProcessId()
#else
#include <unistd.h> // On Linux, use unistd for getpid
#endif

#include "backward.hpp"

/*
 * @brief Logs backtrace here
 */
#include <iostream>
#include <fstream>
#include <filesystem> // For creating directories

void logBackTrace() {
    using namespace backward;
    TraceResolver thisIsAWorkaround;
    StackTrace stackTrace;
    stackTrace.load_here(32); // Load up to 32 frames

    Printer printer;
    printer.print(stackTrace, std::cerr); // Print to std::cerr

    // Always save the report. It used to wait for "y/n" on std::cin, which hangs (or reads an uninitialised value)
    // in a build without a console, and then exited with code 0 without saving anything.
    try {
        std::filesystem::path logDir = "error_log";
        std::error_code ec;
        std::filesystem::create_directories(logDir, ec);

        char stamp[32] = "unknown";
        std::time_t now = std::time(nullptr);
        std::tm tmv{};
#ifdef _WIN32
        localtime_s(&tmv, &now);
#else
        localtime_r(&now, &tmv);
#endif
        std::strftime(stamp, sizeof(stamp), "%Y%m%d_%H%M%S", &tmv);

        std::ofstream logFile(logDir / (std::string("crash_") + stamp + ".txt"), std::ios::trunc);
        if (logFile.is_open()) {
            logFile << "Idesign Engine " << IDESIGN_ENGINE_VERSION << " crash report (" << stamp << ")\n\n";
            printer.print(stackTrace, logFile); // Save stack trace to a file
        }
    }
    catch (...) {
        // never throw out of a crash handler
    }
}


/*
 * @brief Based on the type of severity and what kind of fault it is, logs the backtrace and exits after
 *
 * @param sig: Signal number
 */
void SignalHandler(int sig) {
    std::string errorMessage;

    std::cerr << "Error: signal " << sig << std::endl;
    logBackTrace();
    exit(sig);
}

void SetupSignalHandlers() {
    std::signal(SIGFPE, SignalHandler);  // Handle floating-point exceptions
    std::signal(SIGSEGV, SignalHandler); // Handle segmentation faults
    std::signal(SIGABRT, SignalHandler); // Handle abort signals
    
    std::signal(SIGILL, SignalHandler);  // Handle illegal instructions
    std::signal(SIGTERM, SignalHandler); // Handle termination requests
}
