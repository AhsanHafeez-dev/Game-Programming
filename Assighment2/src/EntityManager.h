#pragma once
#include<vector>
#include<map>
#include <algorithm>
#include "Entity.h"
typedef std::vector<std::shared_ptr<Entity>> EntityVector;
typedef std::map<std::string, EntityVector> EntityMap;
class EntityManager
{
private:    
    EntityVector m_entities;
    EntityMap m_entityMap;
    EntityVector m_Add;
    EntityVector m_Remove;
    int m_totalEntities = 0;

public:
    std::shared_ptr<Entity> addEntity(const std::string &tag);
    
    void update();
    const EntityVector &getEntities();
    const EntityVector &getEntitiesByTag(const std::string &tag);
    int getTotalEntities();
    

};