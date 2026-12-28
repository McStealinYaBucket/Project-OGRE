/* App/util/Statistics.cpp -- October 2013, partial. Starts from the March 2016 source (wave 25). */
#include "stdafx.h"

#include "Util/Statistics.h"

static std::string defaultBaseUrl;

void SetBaseURL(const std::string& baseUrl)
{
	defaultBaseUrl = baseUrl;
}

const std::string& GetBaseURL()
{
	return defaultBaseUrl;
}
