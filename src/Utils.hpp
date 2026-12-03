#pragma once

#include <vector>
#include <string>
#include <filesystem>

class SessionsMonitoring;

typedef unsigned int ui;

namespace utils
{
	enum PUBLIC_ERRORS
	{
		logout_without_login,
		session_not_closed,
		bad_event
	};
	enum PRIVATE_ERRORS
	{
		too_many_arguments = 100,
		file,
		stack_overloaded
	};

	inline const std::vector<std::string> PUBLIC_ERRORS_STRINGS = {"logout_without_login", "session_not_closed", "bad_event"};
	inline const std::vector<std::string> PRIVATE_ERRORS_STRINGS = {"Enter anything information for program!", "Can't open this file!", "Stack is overloaded!"};

	void out(PRIVATE_ERRORS error);

	std::pair<std::string, std::string> splitBySymbol(const std::string &str, char symbol = ' ');

	void clearDirectory(const std::filesystem::path &path);
	void print(const SessionsMonitoring &sessionsMonitoring, const std::filesystem::path &pathToFile);

	void stackWork(const std::filesystem::path &pathToFileIn, const std::filesystem::path &pathToFileOut, bool isTest = false);
}
