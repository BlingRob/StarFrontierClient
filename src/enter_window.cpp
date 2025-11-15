#include "enter_window.h"

#include <iostream>

constexpr std::size_t kMaxLoginAndPasswordLength{64};

EnterWindow::ClientInfo::ClientInfo()
{
    login.reserve(kMaxLoginAndPasswordLength);
    password.reserve(kMaxLoginAndPasswordLength);
}

EnterWindow::EnterWindow(sf::RenderWindow& window, const toml::table& config) : render_window_(window)
{
    // Загрузка текстуры из файла
    if (!enter_window_texture_.loadFromFile(config["login_window"]["enter_image"].value_or("")))
    {
        // Ну нет картинки и нет, фиг с ней, логгируем и пошли дальше
        /// Logg
    }

    enter_window_sprite_.setTexture(enter_window_texture_);

    // Настройка позиции
    enter_window_sprite_.setPosition(0, 0);
}

void EnterWindow::Draw()
{
    ImGui::SetNextWindowSize(ImVec2(350, 300), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(440, 270), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("Login",
                     nullptr,
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse |
                         ImGuiWindowFlags_NoTitleBar))
    {
        ImGui::Dummy(ImVec2(0.0f, 20.0f));

        // Центрируем элементы
        ImGui::SetCursorPosX((ImGui::GetWindowWidth() - 240) * 0.5f);
        ImGui::Text("SpaceCraft wait you! Join us now!");

        ImGui::Dummy(ImVec2(0.0f, 30.0f));

        // Поле логина
        ImGui::SetCursorPosX((ImGui::GetWindowWidth() - 250) * 0.5f);
        ImGui::Text("Login:");
        ImGui::SetCursorPosX((ImGui::GetWindowWidth() - 250) * 0.5f);
        ImGui::SetNextItemWidth(250);
        ImGui::InputText("##login", client_info_.login.data(), kMaxLoginAndPasswordLength);

        ImGui::Dummy(ImVec2(0.0f, 10.0f));

        // Поле пароля
        ImGui::SetCursorPosX((ImGui::GetWindowWidth() - 250) * 0.5f);
        ImGui::Text("Password:");
        ImGui::SetCursorPosX((ImGui::GetWindowWidth() - 250) * 0.5f);
        ImGui::SetNextItemWidth(250);
        ImGui::InputText(
            "##password", client_info_.password.data(), kMaxLoginAndPasswordLength, ImGuiInputTextFlags_Password);

        ImGui::Dummy(ImVec2(0.0f, 30.0f));

        // Кнопка Enter
        ImGui::SetCursorPosX((ImGui::GetWindowWidth() - 200) * 0.5f);
        if (ImGui::Button("Enter", ImVec2(100, 30)))
        {
            // handleLogin();
        }

        ImGui::SameLine();

        // Кнопка Registration
        if (ImGui::Button("Registration", ImVec2(100, 30)))
        {
            // handleRegistration();
        }

        ImGui::End();
    }

    // Отрисовка
    render_window_.draw(enter_window_sprite_);
}