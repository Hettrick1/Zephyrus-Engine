#pragma once

namespace Zephyrus::Debug
{
    /// Defines the types of a log message.
    enum class LogType 
    {
        ZLT_INFO,
        ZLT_LOAD,
        ZLT_WARN,
        ZLT_ERROR,
        ZLT_ASSERT
    };

    /// Defines the sources of a log message.
    enum class Logger 
    {
        ZP_ZEPHYRUS,
        ZP_EDITOR,
        ZP_GAME
    };

    /// Represents a log message.
    struct ZPMessage
    {
        std::string Text;
        LogType Type;
        Logger Logger;
    };
}