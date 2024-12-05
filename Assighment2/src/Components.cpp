#include "common.h"

class CTransform
{
public:
    double angle;
    Vector2 position = {0, 0};
    Vector2 velocity = {0, 0};
    Vector2 scale = {0, 0};
    CTransform(Vector2 position, Vector2 velocity, float a) : position(position), velocity(velocity), angle(a)
    {
    }
};

class CShape
{
public:
    sf::CircleShape shape;
    CShape(float radius, int points, const sf::Color &fill, sf::Color outline, float thickness,float rotationAngle=0) 
    :shape(radius, points)
    {
        shape.setFillColor(fill)                                                                                        ;
        shape.setOutlineColor(outline);
        shape.setOutlineThickness(thickness);
        shape.setOrigin(radius, radius);
        shape.setRotation(rotationAngle);
    }
};

class CCollision
{
public:
    float radius;
    CCollision(float radius) : radius(radius) {}
};
class CScore
{
public:
    int score;
    CScore(int score) : score(score) {}
};

class CInput
{
public:
    bool up = false;
    bool down = false;
    bool left = false;
    bool right = false;
    bool shoot = false;
    bool specialWeapon = false;
    CInput() {}
};


class CLifespan
{
public:
    int lifespan = 0;
    int createdFrame = 0;
    CLifespan(int lifespan, int createdFrame) : lifespan(lifespan), createdFrame(createdFrame) {}
};