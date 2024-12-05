#pragma once
#include <cmath>
#include<SFML/Graphics.hpp>
#include<iostream>
class Vector2{
    public:
    double x, y;

    Vector2(float x, float y);
    Vector2(sf::Vector2f v);

    bool operator==(const Vector2& other) const;
    bool operator!=(const Vector2 &other) const;

    void operator+= (const Vector2& other);
    void operator-=(const Vector2 &other);
    void operator*=(const Vector2 &other);
    void operator*=(float scalar);
    void operator/=(const Vector2 &other);
    operator sf::Vector2f() const;

    Vector2 operator+(const Vector2 &other) const;
    Vector2 operator-(const Vector2& other) const;
    Vector2 operator*(const Vector2& other) const;
    Vector2 operator*(float scalar) const;
    
    double magnitude() const;
    void normalize();
    float distance(const Vector2& other) const;
    Vector2 getDistanceVector(const Vector2 &other) const;
    Vector2 getVelocity(Vector2 destination);
    double getAngle(Vector2 destination);
    double getVectorLength();
    Vector2 getVelocityVectorFromAngle(double angle);
    void print();
};