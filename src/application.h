#pragma once

#include <SFML/Graphics.hpp>
#include <cstdint>
#include <expected>
#include <string>

#include "enter_window.h"

class Application
{
   public:
    Application();
    ~Application();

    int Run();

   private:
    //    std::expected<void, std::uint64_t> mainLoop();

   private:
    sf::RenderWindow window_;

    EnterWindow enter_window_;
};