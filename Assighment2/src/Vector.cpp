#include "Vector.h"
class Vector2
{
public:
    double x, y;

    Vector2(float x, float y):x(x),y(y){}
    Vector2(sf::Vector2f v):x(v.x),y(v.y){}

operator sf::Vector2f() const{
    return sf::Vector2f(x,y);
}
    bool operator==(const Vector2 &other) const{
        return this->x == other.x && this->y == other.y;}
    bool operator==(const Vector2 &other) const
    {
        return this->x != other.x || this->y != other.y;
    }

    void operator+=(const Vector2 &other){
        this->x += other.x;
        this->y += other.y;}

    void operator-=(const Vector2 &other)
    {
        this->x -= other.x;
        this->y -= other.y;
    }

    void operator/=(const Vector2 &other)
    {
        this->x /= other.x;
        this->y /= other.y;
    }

    void operator*=(float scalar)
    {
        this->x *= scalar;
        this->y += scalar;
    }

    Vector2 operator+(const Vector2 &other) const{
        return Vector2(this->x + other.x, this->y + other.y);}


    Vector2 operator-(const Vector2 &other) const{
        return Vector2(this->x - other.x, this->y - other.y);}

        
    Vector2 operator*(float scalar) const{
        return Vector2(scalar * this->x, scalar * this->y);}

    double length(){
        return sqrt(x*x + y*y);
    }
    float distance(const Vector2 &other) const{
        return sqrt((this->x - other.x) * (this->x - other.x) + (this->y - other.y) * (this->y - other.y));
    }

};

