#pragma once

#include <iostream>
#include <sstream>

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>

#include "player.h"
#include "ball.h"


class Game
{
private:
    sf::VideoMode videoMode;
    sf::RenderWindow* window;
    sf::Event event;
    bool endGame;
    
    Player player;

    sf::Font font;
    sf::Text text;
    sf::Text textEndGame;

    std::vector<Ball> balls;
    float spawnTimerMax;
    float spawnTimer;
    int maxBalls;
    int points;

    void initVariables();
    void initWindow();
    void initFont();
    void initText();

public:
    Game();
    ~Game();

    //accessors
    const bool running() const;
    const bool& getEndGame() const;

    //modifiers

    //functions
    void pollEvents();
    void spawnBalls();
    const int randomizeType() const;
    void updatePlayer();
    void updateCollision();
    void updateText();
    void update();

    void renderGui(sf::RenderTarget* target);
    void render();
};