#pragma once

#include <vector>
#include <string>

#include "Utils.hpp"

typedef unsigned int ui;

class SessionsMonitoring
{
	std::vector<std::pair<ui, std::string>> m_errors;
	ui m_successfulSessionsCount;
	ui m_openedSessionsPeak;

public:
	SessionsMonitoring();

	void addError(ui lineWithError, utils::PUBLIC_ERRORS error);
	void incrementSuccessfulSessions();
	void changeOpenedSessionsPeak(ui potentialNewPeak);

	std::vector<std::pair<ui, std::string>> getErrors() const;
	ui getSuccessfulSessionsCount() const;
	ui getOpenedSessionsPeak() const;
};