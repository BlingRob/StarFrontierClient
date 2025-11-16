#include "application.h"

#include <imgui-SFML.h>
#include <imgui.h>

#include "common_configure.h"

Application::Application(const toml::table& config)
    : config_(config),
      logger_(Logging::LoggerFactory::GetLogger(config["logging"]["filename"].value_or(DEFAULT_LOG_FILE))),
      windows_size_(sf::Vector2u(config["window"]["width"].value_or(1280), config["window"]["height"].value_or(720))),
      window_(sf::VideoMode(windows_size_.x, windows_size_.y), "StarFrontierClient"),
      enter_window_(window_, config)
{
    LOG_DEBUG(logger_.get(), __FUNCTION__);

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

            switch (event.type)
            {
                case sf::Event::Closed:
                    window_.close();
                    break;

                case sf::Event::Resized:
                    // Немедленно восстанавливаем фиксированный размер
                    window_.setSize(windows_size_);
                    break;

                case sf::Event::KeyPressed:
                    // Блокируем Alt+Enter (переключение полноэкранного режима)
                    if (event.key.alt && event.key.code == sf::Keyboard::Enter)
                    {
                        // Игнорируем Alt+Enter
                    }
                    break;
            }

            ImGui::SFML::Update(window_, deltaClock.restart());

            enter_window_.Draw();

            // Отрисовка SFML объектов...
            ImGui::SFML::Render(window_);
            window_.display();
        }
    }
    return 0;
}