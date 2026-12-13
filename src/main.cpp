#include "Game.h"
#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode(1040,640), L"Dungeon Quest：失落迷宮",
                            sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);
    Game game;
    using K = sf::Keyboard;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) return 0;
            if (event.type != sf::Event::KeyPressed) continue;
            switch (event.key.code) {
                case K::W: case K::Up:    game.move({0,-1}); break;
                case K::S: case K::Down:  game.move({0,1}); break;
                case K::A: case K::Left:  game.move({-1,0}); break;
                case K::D: case K::Right: game.move({1,0}); break;
                case K::H: game.drink(); break;
                case K::Space: game.fight(false); break;
                case K::G: game.fight(true); break;
                case K::Escape: return 0;
                default: break;
            }
        }
        window.clear(sf::Color(18,17,34));
        sf::RectangleShape wall({39,39});
        wall.setFillColor(sf::Color(72,70,102));
        for (int y=0;y<Map::height;++y)
            for (int x=0;x<Map::width;++x)
                if (!game.map().open({x,y})) {
                    wall.setPosition(20+x*40,20+y*40);
                    window.draw(wall);
                }
        sf::CircleShape token(15,8);
        auto p = game.player().pos();
        token.setPosition(25+p.x*40,25+p.y*40);
        window.draw(token);
        token.setPosition(705,545);
        token.setFillColor(sf::Color::Cyan);
        window.draw(token);
        for (auto& pair : game.monsters()) {
            int id=pair.first;
            token.setPosition(25+id%19*40,25+id/19*40);
            token.setFillColor(game.danger()?sf::Color::Yellow:sf::Color::Red);
            window.draw(token);
        }
        for (auto [id,item] : game.items()) {
            token.setPosition(25+id%19*40,25+id/19*40);
            token.setFillColor(item==Item::Chest?sf::Color::Yellow:sf::Color::Green);
            window.draw(token);
        }
        window.setTitle("Floor "+std::to_string(game.level())+" HP "+std::to_string(game.player().hp())+
            "   H: potions "+std::to_string(game.player().inventory().potions())+
            (game.enemy()?std::string("   ")+game.enemy()->name()+" "+std::to_string(game.enemy()->hp())+"  Space: attack   G: guard":""));
        window.display();
    }
}
