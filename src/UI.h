#pragma once
#include "Game.h"
#include <SFML/Graphics.hpp>

class UI {
    enum class Screen { Title, Help, Play, Bag, Pause, Win, Loss };
    Screen screen = Screen::Title;
    Game game;
    sf::Font font;
    sf::RenderTarget& out;
    void box(int x,int y,int w,int h,unsigned rgb);
    void text(int x,int y,std::string s,int size=18,unsigned rgb=0xf0ebde,bool center=false);
    bool sound;
    sf::VertexArray quads{sf::Quads};
    void flush();
    sf::Clock clock;
    void sprite(const char* const* rows,int x,int y,int scale=3);
    void title();
    void world();
    void panel();
public:
    explicit UI(sf::RenderTarget& target,bool audio=true);
    bool key(sf::Keyboard::Key k);
    void draw();
    bool finished(bool win) const { return screen==(win?Screen::Win:Screen::Loss); }
    bool facingBoss() const { return dynamic_cast<const Boss*>(game.enemy())!=nullptr; }
};
