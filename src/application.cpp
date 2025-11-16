#include "application.h"

#include <imgui-SFML.h>
#include <imgui.h>

Application::Application(const toml::table& config)
    : config_(config),
      window_(sf::VideoMode(config["window"]["width"].value_or(1280), config["window"]["height"].value_or(720)),
              "StarFrontierClient"),
      enter_window_(window_, config)
{
    window_.setFramerateLimit(config["window"]["framerate_limit"].value_or(60u));
    ImGui::SFML::Init(window_);
}

Application::~Application() { ImGui::SFML::Shutdown(); }

int Application::Run()
{
    sf::Clock deltaClock;

    while (window_.isOpen())
    {
        window_.clear();

        sf::Event event;
        while (window_.pollEvent(event))
        {
            ImGui::SFML::ProcessEvent(event);

            if (event.type == sf::Event::Closed)
            {
                window_.close();
            }
        }

        ImGui::SFML::Update(window_, deltaClock.restart());

        enter_window_.Draw();

        // Отрисовка SFML объектов...
        ImGui::SFML::Render(window_);
        window_.display();
    }

    return 0;
}