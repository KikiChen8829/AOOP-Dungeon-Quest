#include "UI.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <imm.h>

#include <string>
#include <fstream>
int main(int argc, char** argv) {
    sf::RenderWindow window(sf::VideoMode(1040,640), L"Dungeon Quest：失落迷宮",
                            sf::Style::Titlebar | sf::Style::Close);
    // This window has no text fields. Keep IME composition from consuming game keys.
    ImmAssociateContext(window.getSystemHandle(), nullptr);
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);
    UI ui(window,argc==1);
    if (argc==2 && std::string(argv[1])=="--replay") {
        sf::Texture capture;
        if (!capture.create(1040,640)) return 2;
        auto save=[&](const char* path) {
            ui.draw();
            capture.update(window);
            window.display();
            return capture.copyToImage().saveToFile(path);
        };
        if (!save("title.png")) return 3;
        using K=sf::Keyboard;
        ui.key(K::F1);
        if (!save("help.png")) return 4;
        ui.key(K::Enter);
        ui.key(K::Enter);
        if (!save("play.png")) return 5;
        ui.key(K::I);
        if (!save("bag.png")) return 6;
        ui.key(K::I);
        ui.key(K::Escape);
        ui.key(K::Escape);
        for (std::string result : {"loss","win"}) {
            std::ifstream replay(result+".txt");
            if (!replay) return 7;
            char key;
            bool boss=false;
            while (replay >> key) {
                ui.key(key=='X'?K::Space:static_cast<K::Key>(K::A+key-'A'));
                if (ui.facingBoss() && !boss) {
                    boss=true;
                    if (!save("boss.png")) return 8;
                }
            }
            if (!ui.finished(result=="win") || !save((result+".png").c_str())) return 9;
            ui.key(K::R);
        }
        return 0;
    }
    sf::Clock repeat;
    sf::Keyboard::Key held=sf::Keyboard::Unknown;
    int delay=250;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) return 0;
            if (event.type == sf::Event::LostFocus ||
                (event.type==sf::Event::KeyReleased && event.key.code==held))
                held=sf::Keyboard::Unknown;
            if (event.type == sf::Event::KeyPressed) {
                if (!ui.key(event.key.code)) return 0;
                held=event.key.code;
                repeat.restart();
                delay=250;
            }
        }
        using K=sf::Keyboard;
        if (repeat.getElapsedTime().asMilliseconds()>=delay &&
            (held==K::W || held==K::A || held==K::S || held==K::D ||
             held==K::Left || held==K::Right || held==K::Up || held==K::Down)) {
            ui.key(held);
            repeat.restart();
            delay=115;
        }
        window.clear();
        ui.draw();
        window.display();
    }
}
