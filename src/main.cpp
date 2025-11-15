// #include <imgui-SFML.h>
// #include <imgui.h>

// #include <SFML/Graphics.hpp>
// #include <iostream>
#include "application.h"

int main()
{
    Application app;
    // sf::RenderWindow window(sf::VideoMode(1280, 720), "SpaceCraftClient");
    // window.setFramerateLimit(60);
    // ImGui::SFML::Init(window);

    // // Загрузка текстуры из файла
    // sf::Texture texture;
    // if (!texture.loadFromFile("enter.jpg")) {
    //     // Обработка ошибки загрузки
    //     return -1;
    // }

    // // Создание спрайта и установка текстуры
    // sf::Sprite sprite;
    // sprite.setTexture(texture);

    // // Настройка позиции
    // sprite.setPosition(0, 0);

    // sf::Clock deltaClock;
    // bool showButton = true;
    // float sliderValue = 0.0f;

    // while (window.isOpen()) {
    //     sf::Event event;
    //     while (window.pollEvent(event)) {
    //         ImGui::SFML::ProcessEvent(event);

    //         if (event.type == sf::Event::Closed) {
    //             window.close();
    //         }
    //     }

    //     ImGui::SFML::Update(window, deltaClock.restart());

    //     // Создание GUI
    //     ImGui::Begin("Control Panel");
    //     ImGui::Text("Hello, SFML + ImGui!");
    //     ImGui::Checkbox("Show Button", &showButton);
    //     ImGui::SliderFloat("Value", &sliderValue, 0.0f, 100.0f);

    //     if (showButton && ImGui::Button("Click Me!")) {
    //         std::cout << "Button clicked!" << std::endl;
    //     }

    //     ImGui::End();

    //     // Отрисовка
    //     window.clear();
    //     window.draw(sprite);
    //     // Отрисовка SFML объектов...
    //     ImGui::SFML::Render(window);
    //     window.display();
    // }

    // ImGui::SFML::Shutdown();
    return app.Run();
}