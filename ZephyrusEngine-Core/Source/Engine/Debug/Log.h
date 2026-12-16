#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <string>

#include <vector>
#include "ILogListener.h"

#include "LogEnum.h"

namespace Zephyrus::Debug
{
    /// Represents the logging system.
    class Log
    {
    public:
        /// Initializes the logging system.
        static void Init();
        /// Shuts down the logging system.
        static void Shutdown();

        /// Logs an info message.
        static void Info(Logger pLogger, const std::string& pMessage);

        /// Logs a loading message.
        static void Load(Logger pLogger, const std::string& pMessage);

        /// Logs a warning.
        static void Warn(Logger pLogger, const std::string& pMessage, const char* pFile, int pLine);

        /// Logs an error.
        static void Error(Logger pLogger, const std::string& pMessage, const char* pFile, int pLine);

        /// Logs a message if the condition is false.
        static void Assert(Logger pLogger, bool pCondition, const std::string& pMessage, const char* pFile, int pLine);

        /// Adds a listener to the log messages.
        static void AddListener(ILogListener* listener);
    private:

        /// Returns the current timestamp.
        static std::string getTimestamp();

        /// Returns the color code of a log type.
        static std::string getColorCode(LogType pType);

        /// Converts a log type to a string.
        static std::string levelToString(LogType pType);

        /// Writes a message to the log.
        static void writeLog(Logger pLogger, LogType pType, const std::string& pMessage, const char* pFile, int pLine);

        static std::vector<ILogListener*> mListeners;
    };
}
/// Logs an info message from the engine.
#define ZP_CORE_INFO(msg)               Zephyrus::Debug::Log::Info(Zephyrus::Debug::Logger::ZP_ZEPHYRUS, msg)
/// Logs a loading message from the engine.
#define ZP_CORE_LOAD(msg)               Zephyrus::Debug::Log::Load(Zephyrus::Debug::Logger::ZP_ZEPHYRUS, msg)
/// Logs a warning from the engine.
#define ZP_CORE_WARN(msg)               Zephyrus::Debug::Log::Warn(Zephyrus::Debug::Logger::ZP_ZEPHYRUS, msg, __FILE__, __LINE__)
/// Logs an error from the engine.
#define ZP_CORE_ERROR(msg)              Zephyrus::Debug::Log::Error(Zephyrus::Debug::Logger::ZP_ZEPHYRUS, msg, __FILE__, __LINE__)
/// Asserts a condition from the engine.
#define ZP_CORE_ASSERT(cond, msg)       Zephyrus::Debug::Log::Assert(Zephyrus::Debug::Logger::ZP_ZEPHYRUS, cond, msg, __FILE__, __LINE__)

/// Logs an info message from the editor.
#define ZP_EDITOR_INFO(msg)             Zephyrus::Debug::Log::Info(Zephyrus::Debug::Logger::ZP_EDITOR, msg)
/// Logs a loading message from the editor.
#define ZP_EDITOR_LOAD(msg)             Zephyrus::Debug::Log::Load(Zephyrus::Debug::Logger::ZP_EDITOR, msg)
/// Logs a warning from the editor.
#define ZP_EDITOR_WARN(msg)             Zephyrus::Debug::Log::Warn(Zephyrus::Debug::Logger::ZP_EDITOR, msg, __FILE__, __LINE__)
/// Logs an error from the editor.
#define ZP_EDITOR_ERROR(msg)            Zephyrus::Debug::Log::Error(Zephyrus::Debug::Logger::ZP_EDITOR, msg, __FILE__, __LINE__)
/// Asserts a condition from the editor.
#define ZP_EDITOR_ASSERT(cond, msg)     Zephyrus::Debug::Log::Assert(Zephyrus::Debug::Logger::ZP_EDITOR, cond, msg, __FILE__, __LINE__)

/// Logs an info message from the game.
#define ZP_INFO(msg)                    Zephyrus::Debug::Log::Info(Zephyrus::Debug::Logger::ZP_GAME, msg)
/// Logs a loading message from the game.
#define ZP_LOAD(msg)                    Zephyrus::Debug::Log::Load(Zephyrus::Debug::Logger::ZP_GAME, msg)
/// Logs a warning from the game.
#define ZP_WARN(msg)                    Zephyrus::Debug::Log::Warn(Zephyrus::Debug::Logger::ZP_GAME, msg, __FILE__, __LINE__)
/// Logs an error from the game.
#define ZP_ERROR(msg)                   Zephyrus::Debug::Log::Error(Zephyrus::Debug::Logger::ZP_GAME, msg, __FILE__, __LINE__)
/// Asserts a condition from the game.
#define ZP_ASSERT(cond, msg)            Zephyrus::Debug::Log::Assert(Zephyrus::Debug::Logger::ZP_GAME, cond, msg, __FILE__, __LINE__)
