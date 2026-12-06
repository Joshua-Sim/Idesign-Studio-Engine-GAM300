#pragma once
///\file Startup.h
///\brief Small header-only helpers for a robust start-up and for diagnosing problems on other people's machines:
///       - EnsureWorkingDirectory(): find Assets/ even when the exe is launched from another folder
///       - ShowFatalError(): tell the user what went wrong instead of crashing silently
///       - FileLogger: mirrors std::cout / std::cerr into Logs/engine.log (the release build has no console window)

#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <mutex>
#include <streambuf>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

#include "EngineConfig.h"

namespace Framework {
namespace Startup {

    /// Folder that contains the running executable (empty if it cannot be determined).
    inline std::filesystem::path GetExecutableDir()
    {
#ifdef _WIN32
        std::vector<wchar_t> buf(1024);
        for (;;)
        {
            const DWORD len = GetModuleFileNameW(nullptr, buf.data(), static_cast<DWORD>(buf.size()));
            if (len == 0) return {};
            if (len < buf.size()) return std::filesystem::path(std::wstring(buf.data(), len)).parent_path();
            buf.resize(buf.size() * 2); // path was truncated: retry with a bigger buffer
        }
#else
        return {};
#endif
    }

    /// The engine loads Assets/, Resource/, Scenes/ ... relative to the working directory.
    /// If Assets/ is not in the current directory but sits next to the executable (a shipped build launched from a
    /// shortcut or another folder), switch to the executable's folder. The Visual Studio workflow (working directory =
    /// project folder) is left untouched.
    inline void EnsureWorkingDirectory()
    {
        std::error_code ec;
        const std::filesystem::path cwd = std::filesystem::current_path(ec);
        if (!ec && std::filesystem::exists(cwd / "Assets", ec)) return;

        const std::filesystem::path exeDir = GetExecutableDir();
        if (!exeDir.empty() && std::filesystem::exists(exeDir / "Assets", ec))
            std::filesystem::current_path(exeDir, ec);
    }

    /// Logs the message and, on Windows, shows it in a message box.
    inline void ShowFatalError(const std::string& title, const std::string& message)
    {
        std::cerr << "[FATAL] " << message << std::endl;
#ifdef _WIN32
        MessageBoxA(nullptr, message.c_str(), title.c_str(), MB_OK | MB_ICONERROR);
#else
        (void)title;
#endif
    }

    /// Writes every character to two stream buffers (the original console and the log file).
    class TeeBuf : public std::streambuf
    {
    public:
        TeeBuf(std::streambuf* original, std::streambuf* file) : m_original(original), m_file(file) {}

    protected:
        int_type overflow(int_type c) override
        {
            if (traits_type::eq_int_type(c, traits_type::eof())) return traits_type::not_eof(c);
            const char ch = traits_type::to_char_type(c);
            std::lock_guard<std::mutex> lock(Mutex());     // physics/job threads also print
            if (m_original) m_original->sputc(ch);         // may fail when there is no console: ignored on purpose
            if (m_file)     m_file->sputc(ch);
            return c;
        }

        int sync() override
        {
            std::lock_guard<std::mutex> lock(Mutex());
            if (m_original) m_original->pubsync();         // failure here (no console) must not break the log file
            return (m_file && m_file->pubsync() != 0) ? -1 : 0;
        }

    private:
        static std::mutex& Mutex() { static std::mutex m; return m; }
        std::streambuf* m_original;
        std::streambuf* m_file;
    };

    /// RAII: while alive, std::cout and std::cerr are also written to Logs/engine.log (previous logs are kept as
    /// engine.1.log ... engine.N.log). Falls back to the temp folder if the install folder is not writable.
    class FileLogger
    {
    public:
        explicit FileLogger(int keepFiles = 5)
        {
            std::error_code ec;
            std::vector<std::filesystem::path> candidates;
            candidates.push_back(std::filesystem::current_path(ec) / "Logs");
            candidates.push_back(std::filesystem::temp_directory_path(ec) / "IdesignEngine" / "Logs");

            for (const auto& dir : candidates)
            {
                std::filesystem::create_directories(dir, ec);
                if (ec) continue;
                Rotate(dir, keepFiles < 2 ? 2 : keepFiles);
                m_path = dir / "engine.log";
                m_file.open(m_path, std::ios::out | std::ios::trunc);
                if (m_file.is_open()) break;
            }
            if (!m_file.is_open()) return; // nowhere to write: keep logging to the console only

            m_oldOut = std::cout.rdbuf();
            m_oldErr = std::cerr.rdbuf();
            m_outTee = std::make_unique<TeeBuf>(m_oldOut, m_file.rdbuf());
            m_errTee = std::make_unique<TeeBuf>(m_oldErr, m_file.rdbuf());
            std::cout.rdbuf(m_outTee.get());
            std::cerr.rdbuf(m_errTee.get());

            std::cout << "=== Idesign Engine " << IDESIGN_ENGINE_VERSION << " | log started " << Now() << " ===" << std::endl;
        }

        ~FileLogger()
        {
            if (m_oldOut) { std::cout.flush(); std::cout.rdbuf(m_oldOut); }
            if (m_oldErr) { std::cerr.flush(); std::cerr.rdbuf(m_oldErr); }
        }

        FileLogger(const FileLogger&) = delete;
        FileLogger& operator=(const FileLogger&) = delete;

        const std::filesystem::path& Path() const { return m_path; }

    private:
        static std::string Now()
        {
            const std::time_t t = std::time(nullptr);
            std::tm tmv{};
#ifdef _WIN32
            localtime_s(&tmv, &t);
#else
            localtime_r(&t, &tmv);
#endif
            char buf[32] = {};
            std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tmv);
            return buf;
        }

        static void Rotate(const std::filesystem::path& dir, int keep)
        {
            std::error_code ec;
            std::filesystem::remove(dir / ("engine." + std::to_string(keep - 1) + ".log"), ec);
            for (int i = keep - 2; i >= 1; --i)
                std::filesystem::rename(dir / ("engine." + std::to_string(i) + ".log"),
                                        dir / ("engine." + std::to_string(i + 1) + ".log"), ec);
            std::filesystem::rename(dir / "engine.log", dir / "engine.1.log", ec);
        }

        std::filesystem::path m_path;
        std::ofstream m_file;
        std::streambuf* m_oldOut = nullptr;
        std::streambuf* m_oldErr = nullptr;
        std::unique_ptr<TeeBuf> m_outTee;
        std::unique_ptr<TeeBuf> m_errTee;
    };

} // namespace Startup
} // namespace Framework
