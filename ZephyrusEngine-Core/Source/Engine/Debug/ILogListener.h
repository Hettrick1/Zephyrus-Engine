#pragma once
#include <string>

#include "LogEnum.h"

namespace Zephyrus::Debug
{
    /// Represents a listener of log messages.
    class ILogListener
    {
    public:
        /// Destructs the log listener.
        virtual ~ILogListener() = default;
        /// Receives a log message.
        virtual void OnLogMessage(const ZPMessage& pMessage) = 0;
    };

}