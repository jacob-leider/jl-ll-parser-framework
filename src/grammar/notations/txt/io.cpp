#include "io.h"
#include "../../../helpers/Logger.h"

#include <optional>
#include <unistd.h>

bool CreateDirectoriesSafe(std::filesystem::path path, Logger &logger)
{
    if (!path.has_filename())
    {
        path = path.parent_path();
    }

    if (!path.empty())
    {
        return std::filesystem::create_directories(path);
    }

    // TODO: Clarify this message
    logger.Log("(Error) Empty path");

    return false;
}

std::optional<TxtPaths> OpenTxtPaths(const std::string &path, Logger &logger)
{
    try
    {
        std::filesystem::path basePath = path;
        std::filesystem::path startPath = basePath / StartSymbolsFileName;
        std::filesystem::path terminalsPath =
            basePath / TerminalSymbolsFileName;
        std::filesystem::path nonterminalsPath =
            basePath / NonterminalSymbolsFileName;

        TxtPaths out{
            .basePath = basePath,
            .startPath = startPath,
            .productionRulesPath = nonterminalsPath,
            .terminalSymbolsPath = terminalsPath,
        };

        return out;
    }
    catch (const std::filesystem::filesystem_error &e)
    {
        // Encoding/conversion or filesystem-related error
        // TODO: Clarify
        logger.Log("(Error) Non-fatal filesystem error");

        return std::nullopt;
    }
    catch (const std::bad_alloc &)
    {
        logger.Log("(Error) Out of memory");

        return std::nullopt;
    }

    // TODO: How is this even reachable?
    logger.Log(
        std::format("(Error) Internal error at {}:{}", __FILE__, __LINE__));

    return std::nullopt;
}

std::optional<TxtWriter> OpenTxtWriter(const TxtPaths &txtPaths, Logger &logger)
{
    std::ofstream startSymbolsStream(txtPaths.startPath);

    if (!startSymbolsStream.is_open())
    {
        logger.Log(std::format("(Error) Couldn't open file \"{}\" for writing",
                               txtPaths.startPath.string()));

        return std::nullopt;
    }

    std::ofstream productionRulesStream(txtPaths.productionRulesPath);

    if (!productionRulesStream.is_open())
    {
        logger.Log(std::format("(Error) Couldn't open file \"{}\" for writing",
                               txtPaths.productionRulesPath.string()));

        return std::nullopt;
    }

    std::ofstream terminalSymbolsStream(txtPaths.terminalSymbolsPath);

    if (!terminalSymbolsStream.is_open())
    {
        logger.Log(std::format("(Error) Couldn't open file \"{}\" for writing",
                               txtPaths.terminalSymbolsPath.string()));

        return std::nullopt;
    }

    TxtWriter txtWriter{
        .startSymbolsStream = std::move(startSymbolsStream),
        .productionRulesStream = std::move(productionRulesStream),
        .terminalSymbolsStream = std::move(terminalSymbolsStream),
    };

    return txtWriter;
}

std::optional<TxtWriter> OpenTxtWriter(const std::string &path, Logger &logger)
{
    auto maybePaths = OpenTxtPaths(path, logger);

    if (!maybePaths.has_value())
    {
        logger.Log("(Error) Couldn't locate/open output files");

        return std::nullopt;
    }

    const auto &txtPaths = maybePaths.value();

    return OpenTxtWriter(txtPaths, logger);
}

std::optional<TxtWriter>
CreateDirectoriesAndOpenOutputStreams(const std::string &path, Logger &logger)
{
    if (std::filesystem::exists(path))
    {
        logger.Log("(Error) Txt base path already exists");
        return std::nullopt;
    }

    auto maybeTxtPaths = OpenTxtPaths(path, logger);

    if (!maybeTxtPaths.has_value())
    {
        logger.Log("(Error) Couldn't open txt output paths for writing");
        return std::nullopt;
    }

    const auto &txtPaths = maybeTxtPaths.value();

    auto maybeBasePath = txtPaths.basePath;
    if (!maybeBasePath.has_value())
    {
        // TODO: Report this back and throw in a final error-checking pass at
        // the top level
        throw std::runtime_error(
            "(Internal) OpenTxtPaths did not assign basePath");
    }

    const auto &basePath = maybeBasePath.value();

    if (!CreateDirectoriesSafe(basePath, logger))
    {
        logger.Log("(Error) Couldn't create requested txt base directory");

        return std::nullopt;
    }

    return OpenTxtWriter(txtPaths, logger);
}
