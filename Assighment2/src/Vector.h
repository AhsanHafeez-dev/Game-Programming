#pragma once
#include <cmath>
#include<SFML/Graphics.hpp>
#include<iostream>
class Vector2{
    public:
    double x, y;
    Vector2(float x, float y) ;
    
    bool operator==(const Vector2& other) const;
    bool operator!=(const Vector2 &other) const;

    void operator+= (const Vector2& other);
    void operator-=(const Vector2 &other);
    void operator*=(const Vector2 &other);
    void operator/=(const Vector2 &other);

    Vector2 operator+(const Vector2& other) const;
    Vector2 operator-(const Vector2& other) const;
    Vector2 operator*(const Vector2& other) const;
    double magnitude() const;
    void normalize() const;
    float distance(const Vector2& other) const;
};