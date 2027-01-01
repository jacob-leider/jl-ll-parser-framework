#pragma once

#include "../../../helpers/Logger.h"
#include "constants.h"

#include <filesystem>
#include <fstream>
#include <optional>

struct TxtPaths
{
    std::optional<std::filesystem::path> basePath;

    std::filesystem::path startPath;
    std::filesystem::path productionRulesPath;
    std::filesystem::path terminalSymbolsPath;
};

struct TxtWriter
{
    std::ofstream startSymbolsStream;
    std::ofstream productionRulesStream;
    std::ofstream terminalSymbolsStream;
};

bool CreateDirectoriesSafe(std::filesystem::path path, Logger &logger);

/// Helper whose purpose is to verify that paths exist
std::optional<TxtPaths> OpenTxtPaths(const std::string &path, Logger &logger);

std::optional<TxtWriter> OpenTxtWriter(const TxtPaths &txtPaths,
                                       Logger &logger);

std::optional<TxtWriter> OpenTxtWriter(const std::string &path, Logger &logger);

std::optional<TxtWriter>
CreateDirectoriesAndOpenOutputStreams(const std::string &path, Logger &logger);
