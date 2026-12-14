#include "Logger.hpp"
#include "Mutex.hpp"

using namespace NS_LOG_MODULE;

int main()
{
    ENABLE_FILE_LOG_STRATEGY();

    LOG(LogLevel::DEBUG) << "hell world" << " 3.14 " << 109 << " hello bit";
    LOG(LogLevel::WARNING) << "hell world" << " 3.14 " << 109 << " hello bit";
    LOG(LogLevel::FATAL) << "hell world" << " 3.14 " << 109 << " hello bit";
    LOG(LogLevel::ERROR) << "hell world" << " 3.14 " << 109 << " hello bit";
    LOG(LogLevel::INFO) << "hell world" << " 3.14 " << 109 << " hello bit";

    ENABLE_CONSOLE_LOG_STRATEGY();
    LOG(LogLevel::DEBUG) << "hell world" << " 3.14 " << 109 << " hello bit";
    LOG(LogLevel::WARNING) << "hell world" << " 3.14 " << 109 << " hello bit";
    LOG(LogLevel::FATAL) << "hell world" << " 3.14 " << 109 << " hello bit";
    LOG(LogLevel::ERROR) << "hell world" << " 3.14 " << 109 << " hello bit";
    LOG(LogLevel::INFO) << "hell world" << " 3.14 " << 109 << " hello bit";

    return 0;
}