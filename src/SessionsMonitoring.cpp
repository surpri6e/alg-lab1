#include "SessionsMonitoring.hpp"

SessionsMonitoring::SessionsMonitoring() : m_errors({}), m_successfulSessionsCount(0), m_openedSessionsPeak(0) {}

void SessionsMonitoring::addError(ui lineWithError, utils::PUBLIC_ERRORS error)
{
	m_errors.push_back({lineWithError, utils::PUBLIC_ERRORS_STRINGS[error]});
}
void SessionsMonitoring::incrementSuccessfulSessions()
{
	m_successfulSessionsCount++;
}
void SessionsMonitoring::changeOpenedSessionsPeak(ui potentialNewPeak)
{
	m_openedSessionsPeak = std::max(potentialNewPeak, m_openedSessionsPeak);
}

std::vector<std::pair<ui, std::string>> SessionsMonitoring::getErrors() const
{
	return m_errors;
}
ui SessionsMonitoring::getSuccessfulSessionsCount() const
{
	return m_successfulSessionsCount;
}
ui SessionsMonitoring::getOpenedSessionsPeak() const
{
	return m_openedSessionsPeak;
}