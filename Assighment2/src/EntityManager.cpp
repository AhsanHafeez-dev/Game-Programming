
#include "EntityManager.h"



std::shared_ptr<Entity> EntityManager::addEntity(const std::string &tag)
{
    
    auto entity = std::shared_ptr<Entity>(new Entity(m_totalEntities++, tag));

    m_Add.push_back(entity);
    return entity;
}

void EntityManager::update() {

    for (auto &entity : m_Add) {
        m_entities.push_back(entity);
        m_entityMap[entity->getTag()].push_back(entity);
    }
    m_Add.clear();
    
    for(auto & entity : m_entities){
        m_entities.erase(std::remove(m_entities.begin(),m_entities.end(),std::shared_ptr<Entity>(entity)),m_entities.end());
     
     auto &e=m_entityMap[entity->getTag()];
     e.erase (  std::remove(e.begin(), e.end(), std::shared_ptr<Entity>(entity)  ) ,e.end()  );
     std::remove(e.begin(), e.end(), std::shared_ptr<Entity>(entity));
    }
m_totalEntities-=m_Remove.size();
m_Remove.clear();
    

}

const EntityVector &EntityManager::getEntities() {return m_entities;}
const EntityVector &EntityManager::getEntitiesByTag(const std::string &tag) {return m_entityMap[tag];}

void EntityManager::removeEntity(Entity &entity) {
    m_entities.erase(
        std::remove(m_entities.begin(),m_entities.end(),std::make_shared<Entity>(entity) ), m_entities.end()
    );

}

int main() { return 0; }