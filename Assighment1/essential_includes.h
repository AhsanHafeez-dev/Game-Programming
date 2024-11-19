
#include <fstream>
#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#define  ABS(a) ((a) > 0 ? (a) : -(a))
void     loadFont(sf::Font &font)                                                                                                   ;
class MyShape
{

public:
    static int       windowLength, windowWidth                                                                                       ;      
    sf::Vector2f     textPosition                                                                                                    ;    
    float            speedX, speedY                                                                                                  ;
    int              length, width                                                                                                   ;
    sf::CircleShape  shape                                                                                                           ;
    sf::Text         text                                                                                                            ;
    sf::Font         font                                                                                                            ;
    std::string      textString                                                                                                      ;
    int textSize                                                                                                                     ;
    MyShape(int noOfSides, int xpos, int ypos, float xs, float ys, int length, int width, sf::Color color, std::string textString, int textSize=18)
    {

        
        sf::CircleShape s(length, noOfSides)                                                                                         ;
        shape = s                                                                                                                    ;
        this->textString=textString                                                                                                  ;
        this->width = width                                                                                                          ;
        this->length = length                                                                                                        ;
        this->textSize = textSize                                                                                                    ;
        speedX = xs                                                                                                                  ;
        speedY = ys                                                                                                                  ;
        shape.setPosition  (xpos, ypos)                                                                                              ;
        shape.setFillColor (color)                                                                                                   ;
        
        float radius = shape.getRadius()                                                                                             ;
        sf::FloatRect textBounds = text.getLocalBounds();
        if (width == -1)
            textPosition.x = xpos + radius ;
        else
            textPosition.x  =   xpos + width/2 ;                                                                                      ;
        textPosition.y  =   ypos + radius                   ;                                                                                      ;

    }
    void increasePosition()
    {
        sf::Vector2 v   = shape.getPosition()                                                                                        ;     
        sf::Vector2 v2  = text .getPosition()                                                                                        ;

        

        float radius = shape.getRadius()                                                                                             ;   
        auto  nextX  = v.x + speedX + radius                                                                                         ;
        auto  nextY  = v.y + speedY + radius                                                                                         ;
        if (nextX > float(windowWidth-radius) || nextX < radius)
        {
            
            
            speedX *= -1                                                                                                            ;
        }
        if(nextY>float(windowLength-radius)||nextY<radius){
            
            speedY *= -1                                                                                                            ;
        }
        
        shape.setPosition(v.x + speedX, v.y + speedY)                                                                               ;
        textPosition.x = v2.x + speedX                                                                                              ;
        textPosition.y = v2.y + speedY                                                                                              ;
        

    }
    static void setWindow(int width,int length){
        
        windowLength = length                                                                                                       ;
        windowWidth  = width                                                                                                        ;
    }
    static sf::Vector2<int> getWindowsNumbers(){
        return sf::Vector2(windowWidth, windowLength)                                                                               ;
    }
};
int MyShape::windowLength = 0                                                                                                       ;
int MyShape::windowWidth  = 0                                                                                                       ;

void loadConfigurationFromFile(std::vector<MyShape> &rectangles, int &a, int &b)                                                    ;  
void main_game_loop(std::vector<MyShape> rectangles, int length, int width)                                                         ;
