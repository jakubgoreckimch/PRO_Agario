#include "ball.h"


Ball::Ball(const sf::RenderWindow& window, int type)
    : type(type)
{
    initShape(window);
}

Ball::~Ball()
{
}

const sf::CircleShape& Ball::getShape() const
{
    return shape;
}

const int &Ball::getType() const
{
    return type;
}

void Ball::initShape(const sf::RenderWindow& window)
{
    shape.setRadius(static_cast<float>(rand()%20+10)); //promień koła

    sf::Color color;

    switch (type)
    {
    case eDeafult:
        color = sf::Color(rand()%255 + 1, rand()%255 + 1, rand()%255 + 1);
        break;

    case eDamaging:
        color = sf::Color::Red;
        shape.setOutlineColor(sf::Color::White);
        shape.setOutlineThickness(4.f);
        break;


    case eHealing:
        color = sf::Color::Green;
        shape.setOutlineColor(sf::Color::White);
        shape.setOutlineThickness(4.f);
        break;

    default:
        break;
    }


    shape.setFillColor(color);
    shape.setPosition(
        sf::Vector2f(
            static_cast<float>(rand() % window.getSize().x - shape.getGlobalBounds().width),   //todo to fix
            static_cast<float>(rand() % window.getSize().y - shape.getGlobalBounds().height)));
}

void Ball::update()
{
}

void Ball::render(sf::RenderTarget &target)
{
    target.draw(shape);
}


