#include "pch.h"
#include "log.h"

void Log::setLogLevel(LogLevel level) {
	m_LogLevel = level;
}

void Log::error(const char* message) {
	if (m_LogLevel >= LogLevel::Error)
		std::cout << "[ERROR]: " << message << std::endl;
}
void Log::warn(const char* message) {
	if (m_LogLevel >= LogLevel::Warn)
		std::cout << "[WARN]: " << message << std::endl;
}
void Log::info(const char* message) {
	if (m_LogLevel >= LogLevel::Info)
		std::cout << "[INFO]: " << message << std::endl;
}

void Log::error(int message) {
	if (m_LogLevel >= LogLevel::Error)
		std::cout << "[ERROR]: " << message << std::endl;
};

void Log::warn(int message) {
	if (m_LogLevel >= LogLevel::Error)
		std::cout << "[ERROR]: " << message << std::endl;
};

void Log::info(int message) {
	if (m_LogLevel >= LogLevel::Error)
		std::cout << "[ERROR]: " << message << std::endl;
};
