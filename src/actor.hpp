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

    Actor *parent;
    std::vector<std::unique_ptr<Actor>> childs;

    Actor();
    Actor(Actor *pa);
    ~Actor()
    {
        parent = nullptr;
        childs.clear();
    }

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

    inline void AddChild()
    {
        childs.push_back(std::make_unique<Actor>(this));
    }

    virtual void OnColliderEnter(Entity *other) override;
    virtual void OnColliderStay(Entity *other) override;
    virtual void OnColliderEnd(Entity *other) override;

    virtual void OnTriggerEnter(Entity *other) override;
    virtual void OnTriggerStay(Entity *other) override;
    virtual void OnTriggerEnd(Entity *other) override;

    void Init();
    void Start();
    void Update();
    void RenderUpdate();
};
#endif



