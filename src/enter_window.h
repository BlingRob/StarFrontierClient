#pragma once

#include <imgui-SFML.h>
#include <imgui.h>

#include <SFML/Graphics.hpp>
#include <toml.hpp>

class EnterWindow
{
   public:
    EnterWindow(sf::RenderWindow& window, const toml::table& config);
    ~EnterWindow() = default;

    void Draw();

   private:
    struct ClientInfo
    {
        ClientInfo();

        std::string login;
        std::string password;
    } client_info_;

   private:
    sf::RenderWindow& render_window_;

    sf::Texture enter_window_texture_;
    sf::Sprite enter_window_sprite_;
};