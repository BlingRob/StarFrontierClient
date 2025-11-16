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

    if (initAudio(config))
    {
        // logg
    }
}

void EnterWindow::Draw()
{
    ImGui::SetNextWindowSize(ImVec2(350, 300), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(550, 400), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("Login",
                     nullptr,
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse |
                         ImGuiWindowFlags_NoTitleBar))
    {
        ImGui::Dummy(ImVec2(0.0f, 20.0f));

        // Центрируем элементы
        ImGui::SetCursorPosX((ImGui::GetWindowWidth() - 240) * 0.5f);
        ImGui::Text("StarFrontier wait you! Join us now!");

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
            click_sound.play();
            // handleLogin();
        }

        ImGui::SameLine();

        // Кнопка Registration
        if (ImGui::Button("Registration", ImVec2(100, 30)))
        {
            click_sound.play();
            // handleRegistration();
        }

        ImGui::End();
    }

    drawAudioControls();

    // Отрисовка
    render_window_.draw(enter_window_sprite_);
}

bool EnterWindow::initAudio(const toml::table& config)
{
    // Загрузка фоновой музыки
    if (!background_music.openFromFile(config["audio"]["enter_background_music"].value_or("")))
    {
        std::cout << "Failed to load background music!" << std::endl;
        // Можно продолжить без музыки
    }
    else
    {
        background_music.setLoop(true);
        background_music.setVolume(30.0f);  // 30% громкости
        background_music.play();
    }

    // Загрузка звуковых эффектов
    if (!clickBuffer.loadFromFile(config["audio"]["click"].value_or("")))
    {
        std::cout << "Failed to load click sound!" << std::endl;
    }
    else
    {
        click_sound.setBuffer(clickBuffer);
    }

    return true;
}

void EnterWindow::drawAudioControls()
{
    ImGui::SetNextWindowSize(ImVec2(350, 80));
    ImGui::SetNextWindowPos(ImVec2(1100, 930));

    if (ImGui::Begin("Audio Controls", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse))
    {
        // Громкость музыки
        float musicVolume{background_music.getVolume()};
        if (ImGui::SliderFloat("Music Volume", &musicVolume, 0.0f, 100.0f))
        {
            background_music.setVolume(musicVolume);
        }

        // Громкость звуков
        float soundVolume{click_sound.getVolume()};
        if (ImGui::SliderFloat("Sound Volume", &soundVolume, 0.0f, 100.0f))
        {
            click_sound.setVolume(soundVolume);
        }

        ImGui::End();
    }
}