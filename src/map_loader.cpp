#include "map_loader.hpp"

#include <vector>
#include <iostream>

#include <glm/glm.hpp>

#include "tile.hpp"
#include "actor.hpp"
#include "create.hpp"

#include <LDtkLoader/Level.hpp>
#include <LDtkLoader/Project.hpp>

void LoadTile(const std::string& filepath,const std::string& layerName,std::vector<Tile> *const tiles)
{
    ldtk::Project ldtk_project;

    ldtk_project.loadFromFile("asset/debug.ldtk");
    const auto& world = ldtk_project.getWorld();

    // std::cout << "World name: " << world.getName() << std::endl;

    const auto& level1 = world.getLevel(0);
    const auto& bg_layer = level1.getLayer("Stage");

    // std::cout << "Layer name: " << bg_layer.getName() << std::endl;
    int i = 0;
    for(const auto& tile : bg_layer.allTiles())
    {
        // std::cout << "Tile " << i++ << std::endl;
        // std::cout << "posiiton : " << tile.getPosition().x << " , " << tile.getPosition().y << std::endl;
        // std::cout << "global posiiton : " << tile.getWorldPosition().x << " , " << tile.getWorldPosition().y << std::endl;
        // std::cout << "cell size : " << tile.getTextureRect().width <<" , "<< tile.getTextureRect().height << std::endl;
        // std::cout << "sprite uv : " << tile.getTextureRect().x <<" , "<< tile.getTextureRect().y << std::endl;
        // std::cout<<std::endl;
        //
        Tile t(glm::vec2(tile.getWorldPosition().x,tile.getWorldPosition().y),glm::vec2(tile.getTextureRect().x,tile.getTextureRect().y));
        tiles->push_back(t);
    }
    // std::cout << "Layer size: " << bg_layer.allTiles().size() << std::endl;
}

void LoadActor(const std::string& filepath,const std::string& layerName,std::vector<std::unique_ptr<Actor>> *const actors)
{
    ldtk::Project ldtk_project;

    ldtk_project.loadFromFile("asset/debug.ldtk");
    const auto& world = ldtk_project.getWorld();

    // std::cout << "World name: " << world.getName() << std::endl;

    const auto& level1 = world.getLevel(0);
    const auto& layer = level1.getLayer("Entity");

    // std::cout << "Layer name: " << layer.getName() << std::endl;
    // int i = 0;
    for(const auto& entity : layer.allEntities())
    {

        // std::cout << "entity name : " << entity.getName() << std::endl;
        // std::cout << "posiiton : " << entity.getPosition().x << " , " << entity.getPosition().y << std::endl;
        // std::cout << "global posiiton : " << entity.getWorldPosition().x << " , " << entity.getWorldPosition().y << std::endl;
        // std::cout << "cell size : " << entity.getTextureRect().width <<" , "<< entity.getTextureRect().height << std::endl;
        // std::cout << "sprite uv : " << entity.getTextureRect().x <<" , "<< entity.getTextureRect().y << std::endl;
        // std::cout<<std::endl;

        if(entity.getName() == std::string("Player"))
        {
            // std::cout<<"ああああああああ"<<std::endl;
            actors->push_back(std::make_unique<Actor>());

            CreatePlayer(actors->back().get(),glm::vec2(entity.getWorldPosition().x,entity.getWorldPosition().y));
            // std::cout<<"いいいいいいいいいいいいいいいい"<<std::endl;
        }
        else if(entity.getName() == std::string("Enemy"))
        {
            // actors->push_back(Actor(entity.getWorldPosition().x,entity.getWorldPosition().y));
        }
        else if(entity.getName() == std::string("NPC"))
        {
            // actors->push_back(Actor(entity.getWorldPosition().x,entity.getWorldPosition().y));
        }
        else
        {
            std::cout << "Unknown entity type: " << entity.getName() << std::endl;
        }

        // actors->push_back(Actor(entity.getWorldPosition().x,entity.getWorldPosition().y));
    }
    // std::cout << "Layer size: " << bg_layer.allTiles().size() << std::endl;
}
