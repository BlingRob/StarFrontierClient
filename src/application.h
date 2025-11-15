#pragma once

#include <SFML/Graphics.hpp>
#include <cstdint>
#include <expected>
#include <string>
#include <toml.hpp>

#include "enter_window.h"

class Application
{
   public:
    Application(const toml::table&);
    ~Application();

    int Run();

   private:
    const toml::table& config_;

    sf::RenderWindow window_;

    EnterWindow enter_window_;
};