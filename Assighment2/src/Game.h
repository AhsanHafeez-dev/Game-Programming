#pragma once
#include "common.h"
#include "Entity.h"
#include "EntityManager.h"

struct PlayerConfig
{
    int SR, CR, FR, FG, FB, OR, OG, OB, OT, V;
    float S;
};
struct EnemyConfig
{
    int SR, CR, OR, OG, OB, OT, VMIN, VMAX, L;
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
    sf::Clock m_clock;

    std::shared_ptr<Entity> m_player;
    public:
        void init(std::string &path);
};
