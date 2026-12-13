#include "UI.h"

#include <string>
int main(int argc, char** argv) {
    sf::RenderWindow window(sf::VideoMode(1040,640), L"Dungeon Quest：失落迷宮",
                            sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);
    UI ui(window);
    if (argc==2 && std::string(argv[1])=="--smoke") {
        sf::Texture capture;
        if (!capture.create(1040,640)) return 2;
        auto save=[&](const char* path) {
            ui.draw();
            capture.update(window);
            window.display();
            return capture.copyToImage().saveToFile(path);
        };
        if (!save("title.png")) return 3;
        ui.key(sf::Keyboard::Enter);
        return save("play.png") ? 0 : 4;
    }
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) return 0;
            if (event.type == sf::Event::KeyPressed && !ui.key(event.key.code)) return 0;
        }
        window.clear();
        ui.draw();
        window.display();
    }
}
