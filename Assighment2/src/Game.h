#pragma once

#include <random>
#include "EntityManager.h"
#include <fstream>
struct PlayerConfig
{
    int SR, CR, FR, FG, FB, OR, OG, OB, OT, V;
    float S;
};
struct EnemyConfig
{
    int SR, CR, OR, OG, OB, OT, VMIN, VMAX, L,SI;
    float SMIN, SMAX;
};
struct BulletConfig
{
    int SR, CR, FR, FG, FB, OR, OG, OB, OT, V, L;
    float S;
};

class Game
{
    sf::RenderWindow m_window; // the window we will draw to
    bool m_paused = false;     // whether we update game logic
    bool m_running = true;     // whether the game is running
    EntityManager m_entities;  // vector of entities to maintain
    sf::Font m_font;           // the font we will use to draw
    sf::Text m_text;
    PlayerConfig m_playerConfig;
    EnemyConfig m_enemyConfig;
    BulletConfig m_bulletConfig;
    int m_score = 0;
    int m_spawnInterval = 1000;
    int m_currentFrame = 0;
    double m_window_width, m_window_height,m_window_fl,m_window_fs;
    sf::Clock m_clock;
    std::shared_ptr<Entity> m_player;
    void readGameConfigurationFromFile(std::string &path);

public:
    Game(std::string &path);
    void update();
    void sMovement();
    void sCollision();
    void sRender();
    void sUserInput();
    
    void run();
    double generateRandomNumber(double min, double max);
    void sEnemySpawner();
    void spawnSmallEnemies(std::shared_ptr<Entity>entity);
    void spawnBullet(std::shared_ptr<Entity> entity,const Vector2 &mousePos);
    void spawnSpecialWeapon(std::shared_ptr<Entity> entity);
    void spawnPlayer();
};








