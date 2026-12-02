/*
 * Copyright (c) 2022 Salesforce, Inc.
 * All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause
 * For full license text, see the LICENSE.txt file in the repo root or https://opensource.org/licenses/BSD-3-Clause
 */
#include "std_helpers.h"
#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

bool STDHelpers::EndsWith(const std::string& str, const std::string& checkStr)
{
	if (checkStr.size() > str.size())
	{
		return false;
	}

	return std::string(str.end() - checkStr.size(), str.end()) == checkStr;
}

bool STDHelpers::StartsWith(const std::string& str, const std::string& checkStr)
{
	if (checkStr.size() > str.size())
	{
		return false;
	}

	return str.substr(0, checkStr.size()) == checkStr;
}

bool STDHelpers::Contains(const std::string& str, const std::string& subStr)
{
	return str.find(subStr) != std::string::npos;
}

void STDHelpers::Erase(std::string& source, const std::string& subStr)
{
	if (!Contains(source, subStr))
	{
		return;
	}

	source.erase(source.find(subStr), subStr.size());
}

void STDHelpers::StripSurrounding(std::string& source, const char c)
{
	const size_t size = source.size();
	size_t start = 0;
	size_t end = size;
	while (start < end && source[start] == c)
	{
		start++;
	}
	// Use "end > start" rather than "end - 1 > start"; the latter underflows
	// when the string is empty and indexes far past the end of the string.
	while (end > start && source[end - 1] == c)
	{
		end--;
	}
	if (end < size)
	{
		source.erase(end, size - end);
	}
	if (start > 0)
	{
		source.erase(0, start);
	}
}

std::string STDHelpers::ToLower(const std::string& source)
{
	std::string result = source;
	std::transform(result.begin(), result.end(), result.begin(), ::tolower);
	return result;
}

void STDHelpers::ReplaceAll(std::string& str, const std::string& find, const std::string& replace)
{
	std::string::size_type pos;
	std::string::size_type startPos = 0;

	while ((pos = str.find(find, startPos)) != std::string::npos)
	{
		str.replace(pos, find.length(), replace);
		startPos = pos + replace.length();
	}
}

std::array<std::string, 2> STDHelpers::SplitAt(const std::string& source, const char c, const size_t startAt)
{
	size_t pos = source.find(c, startAt);
	if (pos != std::string::npos && pos < source.size())
	{
		return { source.substr(startAt, pos - startAt), source.substr(pos + 1) };
	}
	return { source, "" };
}

std::vector<std::string> STDHelpers::SplitOnDelim(const std::string& source, const char delim)
{
	std::vector<std::string> out {};
	std::size_t prev = 0;
	std::size_t curr = source.find(delim, 0);
	while (curr != std::string::npos)
	{
		out.push_back(source.substr(prev, (curr - prev)));
		prev = curr + 1;
		curr = source.find(delim, prev);
	}
	out.push_back(source.substr(prev, -1));
	return out;
}
