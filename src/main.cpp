#include "Application.h"
#include "Sound.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <imm.h>

#include <string>
int main(int argc, char** argv) {
    if (argc==2 && std::string(argv[1])=="--audio-check") return audioCheck()?0:16;
    sf::RenderWindow window(sf::VideoMode(1040,640), L"勇者是隻貓",
                            sf::Style::Titlebar | sf::Style::Close);
    // This window has no text fields. Keep IME composition from consuming game keys.
    ImmAssociateContext(window.getSystemHandle(), nullptr);
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);
    UI ui(window,argc==1);
    if (argc==2 && std::string(argv[1])=="--replay") return runReplay(window,ui);
    return runGame(window,ui);
}
