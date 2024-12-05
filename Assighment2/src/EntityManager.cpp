
#include "EntityManager.h"



std::shared_ptr<Entity> EntityManager::addEntity(const std::string &tag)
{
    
    auto entity = std::shared_ptr<Entity>(new Entity(m_totalEntities++, tag));

    m_Add.push_back(entity);
    
    return entity;
}

void EntityManager::update()
{
    // Add new entities
    for (auto &entity : m_Add)
    {
        // std::cout << "tags : " << entity->getTag() << std::endl;
        m_entities.push_back(entity);
        m_entityMap[entity->getTag()].push_back(entity);
    }
    m_Add.clear();
    // Remove inactive entities from m_entities
    m_entities.erase(std::remove_if(m_entities.begin(), m_entities.end(),
                                  [](std::shared_ptr<Entity> entity)
                                  { return !entity->isActive(); }),
                   m_entities.end());

    // Remove inactive entities from each vector in the map
    for (auto &[key, vec] : m_entityMap)
    {
        vec.erase(std::remove_if(vec.begin(), vec.end(),
                                 [](std::shared_ptr<Entity> entity)
                                 { return !entity->isActive(); }),
                  vec.end());
    }
}

const EntityVector &EntityManager::getEntities() {return m_entities;}
const EntityVector &EntityManager::getEntitiesByTag(const std::string &tag) {return m_entityMap[tag];}


int EntityManager::getTotalEntities() {
     return m_Add.size(); 
     }