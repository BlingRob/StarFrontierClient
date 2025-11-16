#pragma once

#include <imgui-SFML.h>
#include <imgui.h>

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <toml.hpp>

#include "logger/logger.h"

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
    bool initAudio(const toml::table&);
    void drawAudioControls();

   private:
    Logging::Logger& logger_;

    sf::RenderWindow& render_window_;

    sf::Texture enter_window_texture_;
    sf::Sprite enter_window_sprite_;

    // Аудио компоненты
    sf::Music background_music;
    sf::SoundBuffer clickBuffer;
    sf::Sound click_sound;
};