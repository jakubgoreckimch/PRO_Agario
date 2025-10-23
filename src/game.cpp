#include "game.h"

//Constructors
Game::Game()
{
    initVariables();
    initWindow();
    initFont();
    initText();
}

Game::~Game()
{
    delete window;
}


//accessors
const bool Game::running() const
{
    return window->isOpen();
}

const bool& Game::getEndGame() const
{
    return endGame;
}

//functions
void Game::initVariables()
{
    endGame = false;
    spawnTimerMax = 10.f;
    spawnTimer = spawnTimerMax;
    maxBalls = 10;
    points = 0;
}


void Game::initWindow()
{
    videoMode = sf::VideoMode(1200, 900);
    window = new sf::RenderWindow(videoMode, "game 2", sf::Style::Close | sf::Style::Titlebar);
    window->setFramerateLimit(60); //max fps

}

void Game::initFont()
{
    if (!font.loadFromFile("fonts/BBHSansBartle-Regular.ttf"))
    {
        std::cout << "ERROR::GAME::INITFONTS - Failed to load font!" << "\n";
    }
}

void Game::initText()
{
    //gui text
    text.setFont(font);
    text.setFillColor(sf::Color::Cyan);
    text.setCharacterSize(36);
    text.setString("test");

    //end game text
    textEndGame.setFont(font);
    textEndGame.setFillColor(sf::Color::Red);
    textEndGame.setCharacterSize(60);
    textEndGame.setString("GAME OVER");

    sf::Vector2u windowSize = window->getSize();
    textEndGame.setPosition(windowSize.x / 2 - textEndGame.getLocalBounds().width / 2, windowSize.y / 2);

    // textEndGame.setPosition(sf::Vector2f(400, 400));
    
}

void Game::pollEvents()
{
    while(window->pollEvent(event))
    {
        switch (event.type)
        {
            case sf::Event::Closed:
                window->close();
                break;

            case sf::Event::KeyPressed:
                if (event.key.code == sf::Keyboard::Escape)
                {
                    window->close();
                }
                break;

            case sf::Event::MouseButtonPressed:
                break;

            default:
                break;
        }
    }
}

void Game::spawnBalls()
{
    //timer
    if (spawnTimer < spawnTimerMax)
        spawnTimer++;
    else
    {
        if(balls.size() < maxBalls)
        {
            balls.push_back(Ball(*window, randomizeType()));
            spawnTimer = 0.f;
        }
    }
}

const int Game::randomizeType() const
{
    int type = ballTypes::eDeafult;

    int randValue = rand() % 100 + 1; //to set ratio

    if (randValue > 60 && randValue <= 80)
        type = ballTypes::eDamaging;
    else if (randValue > 80 && randValue <= 100)
        type = ballTypes::eHealing;


    return type;
}

void Game::updatePlayer()
{
    player.update(window); 
    
    if (player.getHp() <= 0)
        endGame = true;
}

void Game::updateCollision()
{
    for (size_t i = 0; i < balls.size(); i++)
    {
        if (player.getShape().getGlobalBounds().intersects(balls[i].getShape().getGlobalBounds())) //sprawdza czy ball nie jest w player
        {
            switch (balls[i].getType())
            {
            case ballTypes::eDeafult:
                points++;
                break;

            case ballTypes::eDamaging:
                player.takeDamage(2);
            break;

            case ballTypes::eHealing:
                player.gainHealth(1);
            break;
            
            default:
                break;
            }

            //removed the ball
            balls.erase(balls.begin() + i);
            
        }
    }    
}

void Game::updateText()
{
    std::stringstream ss;

    ss << "Points: " << this->points << "\n"
       << "Health: " << this->player.getHp() << " / " << player.getHpMax() << "\n";

    this->text.setString(ss.str());
}

void Game::update()
{
    pollEvents();

    if (endGame == false)
    {
        spawnBalls();
        updatePlayer();
        updateCollision();
        updateText();
    }
}

void Game::renderGui(sf::RenderTarget* target)
{
    target->draw(text);

}

void Game::render()
{
    window->clear();

    //render staff
    player.render(window);
    
    for (auto i : balls)
    {
        i.render(*window);
    }

    //render gui
    renderGui(window);
    
    if (endGame == true)
        window->draw(textEndGame);

    window->display();
}