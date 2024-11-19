#include "essential_includes.h"
int fontSize = 24;
sf::Color fontColor;
int main()
{

    
    std::vector<MyShape> shapes;
    int length, width;

    loadConfigurationFromFile(shapes,length, width);

    main_game_loop(shapes,length, width);

    return 0;
}





void loadConfigurationFromFile( std::vector<MyShape> &shapes,int &a,int &ba)

{
    sf::Font font;
    
    loadFont(font);
    std::ifstream fin("config.txt");
    std::string name;
    while (fin >> name)
    {


        int length = 0;
        int width = 0;
        int r = 0;
        int g = 0;
        int b = 0;
        int x, y, height;

        float initialSpeedX, initialSpeedY;

        // std::cout << "first word : " << name << std::endl;
        if (name == "window")
        {

            fin >> length >> width;

            a = length;
            ba = width;
        }
        else if (name == "Rectangle")
        {
            // std::cout << "got rectangle"<<std::endl;
            int x, y, height;
            fin >> name >> x >> y >> initialSpeedX >> initialSpeedY >> r >> g >> b >> width >> height;
            std::cout << initialSpeedX << "   " << initialSpeedY<<std::endl;
            
            MyShape shape(4, x, y, initialSpeedX, initialSpeedY, width, height, sf::Color(r, g, b),name,fontSize);
            shapes.emplace_back(shape);
        }
        else if (name == "Circle")
        {
            // std::cout << "got circle" << std::endl;

            int radius;
            fin >> name >> x >> y >> initialSpeedX >> initialSpeedY >> r >> g >> b >> radius;
            
            MyShape shape(30, x, y, initialSpeedX, initialSpeedY, radius, -1, sf::Color(r, g, b),name,fontSize);

            shapes.emplace_back(shape);
        }

        else if (name == "Font")
        {
            
            fin >> name >> fontSize >> r >> g >> b;
            fontColor = sf::Color(r, g, b);
        }
            
                
            
        }
}




void loadFont( sf::Font &font)
{
    if (!font.loadFromFile("fonts/font.ttf"))
    {
        std::cout << "error in loading font" << std::endl;
    }
    else
    {
        std::cout << "font loaded succesfully" << std::endl;
    }
}

void main_game_loop(std::vector<MyShape> circles,int length,int width)
{
    // std::cout<<circles.size()<<std::endl;
    // int x;
    // std::cin >> x;
    // std::cout << "starting"<<std::endl;
    sf::RenderWindow window(sf::VideoMode(width,length), "Assighmet 1");
    MyShape::setWindow(width,length);
    sf::Font font;
    loadFont(font);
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
        
        for (MyShape &circle : circles)
        {

            circle.font = font;
            
            circle.text = sf::Text(circle.textString, font, fontSize);
            circle.text.setFillColor(fontColor);


            circle.text.setPosition(circle.textPosition.x, circle.textPosition.y);
            window.draw(circle.shape);

            window.draw(circle.text);
            circle.increasePosition();
        }

        
        
        window.display();
    }
}



