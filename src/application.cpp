#include "application.h"

#include <imgui-SFML.h>
#include <imgui.h>

Application::Application() : window_(sf::VideoMode(1280, 720), "SpaceCraftClient"), enter_window_(window_)
{
    window_.setFramerateLimit(60);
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