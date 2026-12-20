#pragma once

#include <format>
#include <string>
#include <vector>

std::vector<std::string> usageText();

std::string duplicateTraceFlagWarningText(char flag);

std::vector<std::string> unsupportedTraceFlagWarningText(char flag);
