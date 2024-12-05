
#include "Game.h"


Game::Game(std::string &path)
{    
    readGameConfigurationFromFile(path);
    m_window.create(sf::VideoMode(m_window_width,m_window_height), "Assighment 2");
    m_window.setFramerateLimit(m_window_fl);
    m_spawnInterval = m_enemyConfig.SI; 
    spawnPlayer();
}

double Game::generateRandomNumber(double min, double max)
{

    // Create a random number generator
    std::random_device rd;                                         // Seed for the random number engine
    std::mt19937 gen(rd());                                        // Mersenne Twister engine
    std::uniform_real_distribution<> dis(min,max); // Uniform distribution in the range

    // Generate a random number
    double random_number = dis(gen);
    return random_number;
}

void Game::readGameConfigurationFromFile(std::string &path)
{

    std::ifstream fin(path);
    std::string name;
    while (fin >> name)
    {
        if (name == "Window")
        {
            int height, fl, fs, width;

            fin >> m_window_width >> m_window_height >> m_window_fl >> m_window_fs;

            m_window.setFramerateLimit(fl);
            m_window.setSize(sf::Vector2u(width, height));
        }
        else if (name == "Player")
        {

            int x, y, height;

            fin >> m_playerConfig.SR >> m_playerConfig.CR >> m_playerConfig.S >> m_playerConfig.FR >> m_playerConfig.FG >> m_playerConfig.FB >> m_playerConfig.OR >> m_playerConfig.OG >> m_playerConfig.OB >> m_playerConfig.OT >> m_playerConfig.V;
        }
        else if (name == "Enemy")
        {

            int radius;
            fin >> m_enemyConfig.SR >> m_enemyConfig.CR >> m_enemyConfig.SMIN >> m_enemyConfig.SMAX >> m_enemyConfig.OR >> m_enemyConfig.OG >> m_enemyConfig.OB >> m_enemyConfig.OT >> m_enemyConfig.VMIN >> m_enemyConfig.VMAX >> radius>> m_enemyConfig.L >> m_enemyConfig.SI;
            
        }
        else if (name == "Bullet")
        {

            int radius;
            fin >> m_bulletConfig.SR >> m_bulletConfig.CR >> m_bulletConfig.S >> m_bulletConfig.FR >> m_bulletConfig.FG >> m_bulletConfig.FB >> m_bulletConfig.OR >> m_bulletConfig.OG >> m_bulletConfig.OB >> m_bulletConfig.OT >> m_bulletConfig.V >> m_bulletConfig.L;
        }

        else if (name == "Font")
        {
            int r = 0;
            int g = 0;
            int b = 0;

            int fontSize;
            sf::Color fontColor;
            std::string filename;
            fin >> filename >> fontSize >> r >> g >> b;
            
            if (!m_font.loadFromFile(filename))
            {
                std::cout << "error in loading font" << std::endl;
            }
            else
            {
                std::cout << "font loaded succesfully" << std::endl;
            }
            
            m_text = sf::Text("Score : 0", m_font, 24);
            m_text.setPosition(0, 0);
        }
    }
 }


 void Game::spawnPlayer(){

     m_player = m_entities.addEntity("Player");

     Vector2 midOfScreen = {static_cast<float>(m_window.getSize().x) / 2.0f,
                            static_cast<float>(m_window.getSize().y) / 2.0f};
                            

     m_player->cShape = std::make_shared<CShape>(m_playerConfig.SR, m_playerConfig.V, sf::Color(m_playerConfig.FR, m_playerConfig.FG, m_playerConfig.FB), 
     sf::Color(m_playerConfig.OR, m_playerConfig.OG, m_playerConfig.OB), m_playerConfig.OT,90);

     m_player->cTransform = std::make_shared<CTransform>(midOfScreen, Vector2(0, 0), 0);

     m_player->cCollision = std::make_shared<CCollision>(m_playerConfig.CR);

     m_player->cCollision=std::make_shared<CCollision>(m_playerConfig.CR);
     m_player->cInput = std::make_shared<CInput>();
 }

 void Game::sRender(){
    
    
    
     m_window.clear();
    
     for (std::shared_ptr<Entity> entity : m_entities.getEntities())
     {
        //  std::cout << "tag render " << entity->getTag() << std::endl;
         entity->cShape->shape.rotate(3.f);
         m_window.draw(entity->cShape->shape);
         if(entity->cLifespan!=nullptr){
             
             if (m_currentFrame - entity->cLifespan->createdFrame > entity->cLifespan->lifespan)
                 entity->destroy();
             }
    }
    m_text.setString("Score : " + std::to_string(m_score));
    m_window.draw(m_text);
    
    

    m_window.display();
 }

 void Game::run(){
    while(m_running)
    {
        if(m_paused)
        {
            sRender();
        }
        else
        {
            m_entities.update();
            
            sEnemySpawner();
            sMovement();
            sCollision();
            sUserInput();
            sRender();
        }
        
        m_currentFrame++;
    }
 }




 void Game::sEnemySpawner(){
     
     if (m_currentFrame % m_spawnInterval == 0|| m_currentFrame==0)
     {
         

         auto enemy=m_entities.addEntity("Enemy");


         enemy->cShape = std::make_shared<CShape>(m_enemyConfig.SR, generateRandomNumber(m_enemyConfig.VMIN, m_enemyConfig.VMAX),
                                                     sf::Color(generateRandomNumber(0, 255), generateRandomNumber(0, 255), generateRandomNumber(0, 255)),
                                                     sf::Color(m_enemyConfig.OR, m_enemyConfig.OG, m_enemyConfig.OB), m_enemyConfig.OT, 90);
         
         Vector2 position(generateRandomNumber(0, m_window.getSize().x), generateRandomNumber(0, m_window.getSize().y));
         Vector2 velocity(generateRandomNumber(m_enemyConfig.SMIN, m_enemyConfig.SMAX), generateRandomNumber(m_enemyConfig.SMIN, m_enemyConfig.SMAX));

         enemy->cTransform = std::make_shared<CTransform>(position, velocity, 0);
         
         

         enemy->cCollision = std::make_shared<CCollision>(m_playerConfig.CR);
         
     }
 }

 void Game::sMovement(){

     

     if(m_player->cInput->up)
     {
         m_player->cTransform->position.y -= 1;
     }
     if(m_player->cInput->down)
     {
         m_player->cTransform->position.y += 1;
     }
     if(m_player->cInput->left)
     {
         m_player->cTransform->position.x -= 1;
     }
     if(m_player->cInput->right)
     {
         m_player->cTransform->position.x += 1;
     }
     if(m_player->cInput->shoot){
         auto e = sf::Mouse::getPosition(m_window);
         Vector2 mousepos(e.x,e.y);
         spawnBullet(m_player,mousepos);
         m_player->cInput->shoot = false;
     }
     for (std::shared_ptr<Entity> entity : m_entities.getEntities())
     {
         entity->cTransform->position += entity->cTransform->velocity;
         entity->cShape->shape.setPosition(entity->cTransform->position.x, entity->cTransform->position.y);
     }
 }

void Game::sCollision(){
    for(auto &e:m_entities.getEntitiesByTag("Enemy"))
    {
        sf::Vector2 v = e->cShape->shape.getPosition();
        

        float radius = e->cShape->shape.getRadius();
        auto nextX = v.x + e->cTransform->velocity.x + radius;
        auto nextY = v.y + e->cTransform->velocity.x + radius;
        
        if (nextX > float(m_window_width - radius) || nextX < radius)
        {

            e->cTransform->velocity.x *= -1;
        }
        if (nextY > float(m_window_width - radius) || nextY < radius)
        {

            e->cTransform->velocity.y *= -1;
        }

    }



    for (auto &enemy : m_entities.getEntitiesByTag("Enemy"))
    {
        for(auto &bullet : m_entities.getEntitiesByTag("Bullet"))
        {
            
            auto distance = enemy->cTransform->position.getDistanceVector(bullet->cTransform->position);

            auto r1 = bullet->cCollision->radius ;
            auto r2 = enemy->cCollision->radius;

            auto r3 = distance.getVectorLength();
            
            if (  (r1 + r2) > (r3) )
            {
                // std::cout << "collision" << std::endl;
                enemy->destroy();
                bullet->destroy();
                m_score += enemy->cShape->shape.getPointCount() * 100;
                spawnSmallEnemies(enemy);
            }

            distance = m_player->cTransform->position.getDistanceVector(enemy->cTransform->position);

            r1 = m_player->cCollision->radius;
            r2 = enemy->cCollision->radius;

            r3 = distance.getVectorLength();
            if ((r1 + r2) > (r3))
            {
                
                m_score = 0;
                m_player->destroy();
                spawnPlayer();
            }
        }
        
    }

    

}

void Game::sUserInput()
{
    sf::Event event;
    while(m_window.pollEvent(event)){
        if(event.type==sf::Event::Closed)
        {
            m_window.close();
            m_running = false;
        }
        if(event.type==sf::Event ::KeyPressed)
        {
            if(event.key.code==sf::Keyboard::Up||event.key.code==sf::Keyboard::W){m_player->cInput->up = true;}
            else if(event.key.code==sf::Keyboard::Down||event.key.code==sf::Keyboard::S){m_player->cInput->down = true;}
            else if(event.key.code==sf::Keyboard::Left||event.key.code==sf::Keyboard::A){m_player->cInput->left = true;}
            else if(event.key.code==sf::Keyboard::Right||event.key.code==sf::Keyboard::D){m_player->cInput->right = true;}
            
        }
        else if(event.type==sf::Event::MouseButtonPressed)
        {
            if(event.mouseButton.button==sf::Mouse::Left){m_player->cInput->shoot = true;}
            if(event.mouseButton.button==sf::Mouse::Right){m_player->cInput->specialWeapon = true;}
            // std::cout<<"mouse clicked"<<std::endl;
        }

        else if(event.type==sf::Event::KeyReleased)
        {
            if(event.key.code==sf::Keyboard::Up||event.key.code==sf::Keyboard::W){m_player->cInput->up = false;}
            else if(event.key.code==sf::Keyboard::Down||event.key.code==sf::Keyboard::S){m_player->cInput->down = false;}
            else if(event.key.code==sf::Keyboard::Left||event.key.code==sf::Keyboard::A){m_player->cInput->left = false;}
            else if(event.key.code==sf::Keyboard::Right||event.key.code==sf::Keyboard::D){m_player->cInput->right = false;}
        }

        else if(event.type==sf::Event::MouseButtonReleased){
            if(event.mouseButton.button==sf::Mouse::Left){m_player->cInput->shoot = false;}
            if(event.mouseButton.button==sf::Mouse::Right){m_player->cInput->specialWeapon = false;}

        }
    }
}

void Game::spawnBullet(std::shared_ptr<Entity> entity, const Vector2 &mousePos)
{
    
    auto bullet = m_entities.addEntity("Bullet");

    bullet->cShape = std::make_shared<CShape>(m_bulletConfig.SR, m_bulletConfig.V, sf::Color(m_bulletConfig.FR, m_bulletConfig.FG, m_bulletConfig.FB),
                                              sf::Color(m_bulletConfig.OR, m_bulletConfig.OG, m_bulletConfig.OB), m_bulletConfig.OT, 45);

    Vector2 position = entity->cTransform->position;
    double angle=entity->cTransform->position.getAngle(mousePos);
    Vector2 velocity(m_bulletConfig.S * std::cos(angle), m_bulletConfig.S * std::sin(angle));
    bullet->cLifespan = std::make_shared<CLifespan>(m_bulletConfig.L, m_currentFrame);


    bullet->cTransform = std::make_shared<CTransform>(position, velocity, 0);

    bullet->cCollision = std::make_shared<CCollision>(m_bulletConfig.CR);
}

void Game::spawnSmallEnemies(std::shared_ptr<Entity> entity)
{
    int no_of_sides = entity->cShape->shape.getPointCount();
    double angle = 360 / no_of_sides;
    double s = 0;
    double radius = entity->cShape->shape.getRadius() / 2;
    sf::Color fillColor = entity->cShape->shape.getFillColor();
    sf::Color outlineColor = entity->cShape->shape.getOutlineColor();
    Vector2 position = entity->cShape->shape.getPosition();
    Vector2 v = entity->cTransform->velocity;

    for (int i = 0; i < no_of_sides; i++)
    {
        
        auto small_entity = m_entities.addEntity("SmallEnemy");
        small_entity->cShape = std::make_shared<CShape>(radius, no_of_sides, fillColor,outlineColor, m_enemyConfig.OT, 45);
        Vector2 velocity=entity->cTransform->velocity.getVelocityVectorFromAngle(s);
        small_entity->cTransform = std::make_shared<CTransform>(position, velocity, 0);
        velocity.print();
        small_entity->cLifespan = std::make_shared<CLifespan>(m_enemyConfig.L, m_currentFrame);
        angle += angle;
        s += angle;
    }
}