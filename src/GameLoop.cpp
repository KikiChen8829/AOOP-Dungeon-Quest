#include "Application.h"

int runGame(sf::RenderWindow& window, UI& ui) {
    sf::Clock repeat,frame;
    bool focused=window.hasFocus();
    sf::Keyboard::Key held=sf::Keyboard::Unknown;
    int delay=250;
    while (window.isOpen()) {
        auto elapsed=frame.restart();
        if (focused) ui.tick(elapsed);
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) return 0;
            if (event.type==sf::Event::MouseMoved)
                ui.hover(event.mouseMove.x,event.mouseMove.y);
            if (event.type==sf::Event::MouseButtonPressed && event.mouseButton.button==sf::Mouse::Left) {
                held=sf::Keyboard::Unknown;
                if (!ui.click(event.mouseButton.x,event.mouseButton.y)) return 0;
            }
            if (event.type==sf::Event::LostFocus) {
                focused=false;
                ui.stopWalking();
            }
            if (event.type==sf::Event::GainedFocus) {
                focused=true;
                frame.restart();
            }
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
        ui.update();
        window.clear();
        ui.draw();
        window.display();
    }
    return 0;
}
