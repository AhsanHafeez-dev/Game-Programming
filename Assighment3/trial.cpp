#include<SFML/Graphics.hpp>
#include<iostream>
bool checkCollision(sf::RectangleShape rect1, sf::RectangleShape rect2);
int main()
{
    sf::RenderWindow window(sf::VideoMode(800, 600), "My window");  
    sf::RectangleShape rect;
    rect.setSize(sf::Vector2f(100, 100));
    rect.setFillColor(sf::Color::Red);
    rect.setPosition(100, 100);
    rect.setOrigin(50, 50);
    rect.setRotation(45);
    

    sf::RectangleShape rect2;
    rect2.setSize(sf::Vector2f(100, 100));
    rect2.setFillColor(sf::Color::Red);
    rect2.setPosition(200, 200);
    rect2.setOrigin(50, 50);
    rect2.setRotation(45);

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
        }
        window.clear();
        window.draw(rect);
        window.draw(rect2);
        window.display();
    auto a=rect.getPosition();
    auto b=rect2.getPosition();
    rect.setPosition(a.x + 0.4f, a.y);
    
    if (checkCollision(rect, rect2))
    {
        std::cout << "collsion" << "\t";
    }
    else{
        std::cout << "NOcollsion" << "\t";
    }

 
}

return 0;
}

bool checkCollision(sf::RectangleShape rect1, sf::RectangleShape rect2) {
 
    sf::FloatRect rect1Bounds = rect1.getGlobalBounds();
    sf::FloatRect rect2Bounds = rect2.getGlobalBounds();

    return rect1Bounds.intersects(rect2Bounds);
}