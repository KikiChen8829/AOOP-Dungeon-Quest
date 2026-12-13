#include <SFML/Graphics.hpp>
#include <cassert>
int main() {
    sf::Image image;
    image.create(8, 8, sf::Color::Red);
    assert(image.getPixel(4, 4) == sf::Color::Red);
}
