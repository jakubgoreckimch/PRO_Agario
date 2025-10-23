#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>

enum ballTypes
{
    eDeafult = 0,
    eDamaging,
    eHealing,
    eNrOfTypes
};

class Ball
{
private:
    sf::CircleShape shape;

    int type;

    void initShape(const sf::RenderWindow& window);
    
public:
    Ball(const sf::RenderWindow& window, int type);
    virtual ~Ball();

    //accessor
    const sf::CircleShape& getShape() const;
    const int& getType() const;

    //functions
    void update();
    void render(sf::RenderTarget& target);
};
