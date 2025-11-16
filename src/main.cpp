#include <filesystem>
#include <toml.hpp>

#include "application.h"
#include "common_configure.h"

int main()
{
    toml::table cfg;

    const std::string config_file_path{"cfg.toml"};

    if (!std::filesystem::exists(config_file_path))
    {
        throw std::runtime_error("Config file not found: " + config_file_path);
    }

    cfg = toml::parse_file(config_file_path);

    Logging::LoggerFactory::Init(cfg);

    auto logger{Logging::LoggerFactory::GetLogger(cfg["logging"]["filename"].value_or(DEFAULT_LOG_FILE))};

    try
    {
        LOG_INFO(logger.get(), "Application initialization...");
        Application app(cfg);
        LOG_INFO(logger.get(), "Application initialization completed.");

        return app.Run();
    }
    catch (const std::exception& ex)
    {
        LOG_CRITICAL(logger.get(), "Exception caught in main: {}", ex.what());
        return EXIT_FAILURE;
    }
}