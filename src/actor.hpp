#ifndef ___ACTOR_HPP___
#define ___ACTOR_HPP___

#include "entity.hpp"
#include "components/component.hpp"

#include <memory>
#include <iostream>

// INFO: ####################################################################
// INFO: Actor
// INFO: ####################################################################
class Actor : public Entity
{
private:

    std::vector<std::shared_ptr<Component>> components;
public:

    Actor();
    ~Actor() = default;

    template<typename T>
    std::shared_ptr<T> AddComponent()
    {
        for(auto& c : components)
        {
            if(dynamic_pointer_cast<T>(c))
            {
                // std::cout << "Actor::AddComponent() component not found" << std::endl;
                return nullptr;
            }
        }

        components.push_back(std::make_shared<T>(this));
        return dynamic_pointer_cast<T>(components.back());
    }

    template<typename T>
    std::shared_ptr<T> GetComponent()
    {
        for(auto& c : components)
        {
            if(dynamic_pointer_cast<T>(c))
            {
                return dynamic_pointer_cast<T>(c);
            }
        }
        // std::cout << "Actor::GetComponent() component not found" << std::endl;
        return nullptr;
    }

    void Init();
    void Start();
    void Update();
    void RenderUpdate();
};



//
// #include "screen.hpp"
// #include "scripts/PlayerController.hpp"
//
// void CreateActor(const glm::vec2 p,Actor* actor)
// {
//     actor->AddComponent<Transform>()->position = p * glm::vec2(CELL_SCALE,CELL_SCALE);
//     actor->AddComponent<CircleCollider>();
//     actor->AddComponent<SpriteRenderer>();
//     actor->AddComponent<CharacterMovement>();
//
//     actor->AddComponent<PlayerController>();
//
//     actor->tag = Tag::Player;
// }
//

#endif



