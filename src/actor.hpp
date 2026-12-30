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
    std::vector<std::shared_ptr<Actor>> childs;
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
        return nullptr;
    }



    void AddChild(std::shared_ptr<Actor> actor)
    {
        childs.push_back(actor);
    }

    std::vector<std::shared_ptr<Actor>>* getChilds()
    {
        return &childs;
    }


    void SetColiderEvent_Enter(Entity* ac);


    void Init();
    void Start();
    void Update();
    void RenderUpdate();
};
#endif



