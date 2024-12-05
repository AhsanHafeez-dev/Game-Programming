#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include <vector>
#include<fstream>
#include<memory>
#include "essential_includes.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// int getNumber()                                                                                              ;

class Student{
    private:
        std::string         name                                                                                ;
        int                 roll                                                                                ;
    public:
        Student(std::string name, int roll)
        :name(name),
         roll(roll)
         { }
         
};

class Shape{
    private:
        int numberOfSides;
        int length;
        int width;
        int r,g,b;
    public:
    Shape(int numberOfSides, int length, int width, int r, int g, int b)
    :numberOfSides(numberOfSides),
    length(length),
    width(width),
    r(r),
    g(g),
    b(b)
    {}

};
class Shapes
{

private:
    std::vector<Shape> shapes;
public:
    void addStudent(Shape &student){shapes.push_back(student);}
    void loadShapesFromFile()
    {
        std::ifstream fin("ah.txt");
        
        while (fin)
        {

            std::string name;
            int numberOfSides = 0;
            int length = 0;
            int width = 0;
            int r = 0;
           int  g = 0;int  b = 0;
            fin >> name;
            if(name == "window"){
                fin >> length >> width;
                std::cout<<"window : "<<length<<" "<<width<<std::endl;
            }
            else if(name == "square"){
                fin >>  r >> g >> b >> length;
                std::cout << "square : " << " " << r << " " << g << " " << b<<" " << length << std::endl;
            }
            else if(name == "triangle"){
                fin >> r >> g >> b >> length;
                std::cout << "triangle : "<<r<<" "<<g<<" "<<b<<" " << length << std::endl;
            }
            else if(name == "rectangle"){
                fin >> r >> g >> b >> length>>width;
                
                std::cout << name << " : " << r << " " << g << " " << b << " " << length << " " << width << std::endl;
            }
        }
        }
    const std::vector<Shape> & getShapes(){return shapes;}
};
// int main()
// {

//     std::vector<sf::CircleShape> circles;
//     std::vector<sf::RectangleShape> rectangles;
//     int length, width;

//     loadConfigurationFromFile(circles, rectangles, length, width);
//     // std::cout << "Loading" << std::flush; // Flush buffer immediately

//     // for (int i = 0; i < 5; ++i)
//     // {
//     //     std::this_thread::sleep_for(std::chrono::milliseconds(500));
//     //     std::cout << "." << std::flush; // Flush after each dot to show progress
//     // }

//     // std::cout << "\nDone!" << std::endl; // endl adds a newline and flushes the buffer

//     // string name = "ahsan" + " " + "hafeez";
//     // std::string fname = "ahsan";
//     // std::string name = fname + " " + "hafeez";
//     // getNumber();  // linking error

//     // Shapes shapes;
//     // shapes.loadShapesFromFile();

//     std::cout << MIN(2, 3) << std::endl;
    
    
//     return 0;
// }

void loadConfigurationFromFile(std::vector<sf::CircleShape> &circles, std::vector<sf::RectangleShape> &rectangles, int &a, int &ba){
    std::ifstream fin("config.txt");
    std::string name;
    int length = 0;
    int width = 0;
    int r = 0;
    int g = 0;
    int b = 0;
    int x, y, height;
   
   float initialSpeedX, initialSpeedY;
    while (fin>>name)
    {
        try{
        if(name=="window"){
            std::cout << "window"<<std::endl;
        }
        if(name=="Rectangle")
        {
            std::cout << "Rectangle" << std::endl;
            fin >> name;
            
            fin >> x;
            fin >> y;
            fin >> initialSpeedX;
            std::cout << initialSpeedX;
            fin >> initialSpeedY;
            std::cout << initialSpeedY;
            fin >> r;
            fin >> g;
            fin >> b;
            fin >> width;
            fin >> name;
            // std::cout << name;
        }
        }
        catch(const char *msg ){
            std::cout << msg;
        }
        // std::cout << name << "  ";
    }
    
    std::cout << std::endl << "loop ended";
}