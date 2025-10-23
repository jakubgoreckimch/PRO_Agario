#include "player.h"

Player::Player(float x, float y)
{
    shape.setPosition(x, y);

    initVariables();
    initShape();
}

Player::~Player()
{
}

const sf::RectangleShape& Player::getShape() const
{
    return shape;
}

const int & Player::getHp() const
{
    return hp;
}

const int & Player::getHpMax() const
{
    return hpMax;
}

void Player::initVariables()
{
    movementSpeed = 6.f;
    hpMax = 10;
    hp = hpMax;
}

void Player::initShape()
{
    shape.setFillColor(sf::Color::Cyan);
    shape.setSize(sf::Vector2f(70.f, 70.f));

}

void Player::takeDamage(const int damage)
{
    if (hp > 0)
        hp -= damage;

    if (hp < 0)
        hp = 0;
}

void Player::gainHealth(const int health)
{
    if (hp < hpMax)
        hp += health;

    if (hp > hpMax)
        hp = hpMax;
}

void Player::updateInput()
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
    {
        shape.move(-movementSpeed, 0.f);
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
    {
        shape.move(movementSpeed, 0.f);
    }
    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
    {
        shape.move(0.f, -movementSpeed);
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
    {
        shape.move(0.f, movementSpeed);
    }
}

void Player::updateWindowBoundsCollision(const sf::RenderTarget *target)
{
    sf::FloatRect playerBounds = shape.getGlobalBounds();

    // left
    if(playerBounds.left <= 0.f)
        shape.setPosition(0.f, playerBounds.top);
    
    //right
    if (playerBounds.left + playerBounds.width >= target->getSize().x)
        shape.setPosition(target->getSize().x - playerBounds.width, playerBounds.top);

    playerBounds = shape.getGlobalBounds(); //refresh position

    // top
    if(playerBounds.top <= 0.f)
        shape.setPosition(playerBounds.left, 0.f);
    
    //bottom
    if (playerBounds.top + playerBounds.height >= target->getSize().y)
        shape.setPosition(playerBounds.left, target->getSize().y - playerBounds.height);
}

void Player::update(const sf::RenderTarget* target)
{
    //window bounds collision
    updateInput();
    updateWindowBoundsCollision(target);
}

void Player::render(sf::RenderTarget* target)
{
    target->draw(shape);
}
