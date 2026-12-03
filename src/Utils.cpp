#include "Utils.hpp"

#include <iostream>
#include <fstream>
#include <map>
#include <chrono>
#include <iomanip>
#include <algorithm>

#include "Stack.hpp"
#include "SessionsMonitoring.hpp"

namespace utils
{
	void out(PRIVATE_ERRORS error)
	{
		std::cerr << PRIVATE_ERRORS_STRINGS[static_cast<ui>(error) - 100u];
		exit(static_cast<ui>(error));
	}

	std::pair<std::string, std::string> splitBySymbol(const std::string &str, char symbol)
	{
		std::size_t symbolPosition = str.find(symbol);
		if (symbolPosition == std::string::npos)
			return {str, ""};
		return {str.substr(0, symbolPosition), str.substr(symbolPosition + 1)};
	}

	void clearDirectory(const std::filesystem::path &path)
	{
		if (std::filesystem::exists(path) && std::filesystem::is_directory(path))
		{
			std::filesystem::remove_all(path);
		}

		std::filesystem::create_directory(path);
		std::filesystem::create_directory(path / "robustness");
		std::filesystem::create_directory(path / "overlap-public");
	}

	void print(const SessionsMonitoring &sessionsMonitoring, const std::filesystem::path &pathToFile)
	{
		std::ofstream file(pathToFile);

		if (!file.is_open())
			out(PRIVATE_ERRORS::file);

		const auto errors = sessionsMonitoring.getErrors();
		const auto successfulSessionsCount = sessionsMonitoring.getSuccessfulSessionsCount();
		const auto openedSessionsPeak = sessionsMonitoring.getOpenedSessionsPeak();

		for (std::size_t i = 0; i < errors.size(); i++)
		{
			file << "ERROR " << errors[i].first << " " << errors[i].second << std::endl;
		}
		file << "SESSIONS " << successfulSessionsCount << std::endl;

		file.close();
	}

	void stackWork(const std::filesystem::path &pathToFileIn, const std::filesystem::path &pathToFileOut, bool isTest)
	{
		std::ifstream file(pathToFileIn);

		if (!file.is_open())
			out(PRIVATE_ERRORS::file);

		std::map<std::string, Stack<ui>> usersStacks;
		auto sessionsMonitoring = SessionsMonitoring();

		std::string line;
		ui lineCount = 0;
		ui globalSessionsPeak = 0;

		// CLOCK START
		auto start = std::chrono::high_resolution_clock::now();
		// CLOCK START

		while (std::getline(file, line))
		{
			lineCount++;

			if (line.empty())
				continue;

			auto [command, name] = splitBySymbol(line);

			if (usersStacks[name].current_size() == Stack<ui>::MAX_STACK_SIZE)
			{
				file.close();

				if (isTest)
					break;
				else
				{
					out(PRIVATE_ERRORS::stack_overloaded);
				}
			}

			if ((command != "LOGIN" && command != "LOGOUT") || name == "")
			{
				sessionsMonitoring.addError(lineCount, PUBLIC_ERRORS::bad_event);
				continue;
			}

			if (command == "LOGIN")
			{
				usersStacks[name].push_back(lineCount);
				globalSessionsPeak++;
				sessionsMonitoring.changeOpenedSessionsPeak(globalSessionsPeak);
				continue;
			}

			if (command == "LOGOUT")
			{
				if (usersStacks[name].current_size() == 0)
				{
					sessionsMonitoring.addError(lineCount, PUBLIC_ERRORS::logout_without_login);
					continue;
				}
				else
				{
					sessionsMonitoring.incrementSuccessfulSessions();
					usersStacks[name].pop_back();
					globalSessionsPeak--;
					continue;
				}
			}
		}

		std::vector<ui> unclosedLines;
		for (auto &[name, stack] : usersStacks)
		{
			while (stack.current_size() > 0)
			{
				auto lastElement = stack.get_last_element();
				if (lastElement.has_value())
				{
					unclosedLines.push_back(lastElement.value());
				}
				stack.pop_back();
			}
		}

		if (!unclosedLines.empty())
		{
			std::sort(unclosedLines.begin(), unclosedLines.end());
			for (ui lineNum : unclosedLines)
			{
				sessionsMonitoring.addError(lineNum, PUBLIC_ERRORS::session_not_closed);
			}
		}

		// CLOCK END
		auto end = std::chrono::high_resolution_clock::now();
		auto microsec = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
		std::cout << std::left << std::setw(80) << pathToFileIn << std::right << std::setw(20) << microsec << '\n';
		// CLOCK END

		file.close();

		print(sessionsMonitoring, pathToFileOut);
	}
}