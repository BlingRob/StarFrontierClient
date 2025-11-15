#include <filesystem>
#include <toml.hpp>

#include "application.h"

int main()
{
    toml::table cfg;

    const std::string config_file_path{"cfg.toml"};

    if (!std::filesystem::exists(config_file_path))
    {
        throw std::runtime_error("Config file not found: " + config_file_path);
    }

    cfg = toml::parse_file(config_file_path);

    Application app(cfg);

    return app.Run();
}