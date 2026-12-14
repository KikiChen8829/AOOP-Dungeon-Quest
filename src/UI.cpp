#include "UI.h"
#include "Sound.h"

UI::UI(sf::RenderTarget& target,bool audio) : out(target), sound(audio) {
    if (sound) enableAudio(true);
    if (!font.loadFromFile("C:/Windows/Fonts/msjhbd.ttc") && !font.loadFromFile("C:/Windows/Fonts/msjh.ttc"))
        font.loadFromFile("C:/Windows/Fonts/msyh.ttc");
}

void UI::draw() {
    buttons.clear();
    box(0,0,1040,640,0xfff6e5);
    if (screen==Screen::Title) {
        title();
        return;
    }
    if (screen==Screen::Help) {
        drawHelp();
        return;
    }
    world();
    panel();
    if (screen==Screen::Play) return;
    drawOverlay();
}
