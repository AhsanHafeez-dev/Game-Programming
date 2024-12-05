#include "Vector.h"

    Vector2::Vector2(float x, float y):x(x),y(y){}
    Vector2:: Vector2(sf::Vector2f v):x(v.x),y(v.y){}

 Vector2::operator sf::Vector2f() const{
    return sf::Vector2f(this->x,this->y);
}
    bool Vector2::operator==(const Vector2 &other) const{
        return this->x == other.x && this->y == other.y;}
    bool Vector2::operator!=(const Vector2 &other) const
    {
        return this->x != other.x || this->y != other.y;
    }

    void Vector2::operator+=(const Vector2 &other)
    {
        this->x += other.x;
        this->y += other.y;
    }

    void Vector2::operator-=(const Vector2 & other)
    {
        this->x -= other.x;
        this->y -= other.y;
    }

    void Vector2::operator/=(const Vector2 &other)
    {
        this->x /= other.x;
        this->y /= other.y;
    }

    void Vector2::operator*=(float scalar)
    {
        this->x *= scalar;
        this->y += scalar;
    }

    Vector2 Vector2::operator+(const Vector2 &other) const
    {
        return Vector2(this->x + other.x, this->y + other.y);
    }

    Vector2 Vector2::operator-(const Vector2 &other) const
    {
        return Vector2(this->x - other.x, this->y - other.y);
    }

    Vector2 Vector2::operator*(float scalar) const
    {
        return Vector2(scalar * this->x, scalar * this->y);
    }

    double Vector2::getVectorLength()
    {
        return sqrt(x*x + y*y);
    }
    Vector2 Vector2::getDistanceVector(const Vector2 &other) const{
        return Vector2(other.x - this->x, other.y - this->y);
    }

    Vector2   Vector2::getVelocity(Vector2 destination){
        Vector2 distanceVector = getDistanceVector(destination);
        return Vector2(distanceVector.x, distanceVector.y);
    }
    Vector2    Vector2::getVelocityVectorFromAngle(double angle){
        float s=getVectorLength();
        
        return Vector2(s*cos(angle),s*sin(angle));
    }
    double Vector2::getAngle(Vector2 destination){
        Vector2 distanceVector = getDistanceVector(destination);
        return atan2f(distanceVector.y, distanceVector.x);
    }
    void Vector2::normalize(){
        float length = getVectorLength();
        this->x /= length;
        this->y /= length;
    }

void Vector2::print(){
    std::cout << "(" << this->x << "," << this->y << ")"<<std::endl;
}
