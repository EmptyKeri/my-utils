#pragma once

class Log {
public:
	enum LogLevel
	{
		Error = 0,
		Warn,
		Info
	};

private:
	LogLevel m_LogLevel = LogLevel::Info;
public:
	void setLogLevel(LogLevel level);
	void error(const char* message);
	void warn(const char* message);
	void info(const char* message);

	void error(int message);
	void warn(int message);
	void info(int message);
};
