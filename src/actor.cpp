#include "actor.hpp"
#include "components/script.hpp"
#include "components/component.hpp"
#include "components/sprite_renderer.hpp"
#include <memory>

// INFO: ####################################################################
// INFO: Actor
// INFO: ####################################################################

void Actor::Init()
{

}

Actor::Actor()
{

}

void Actor::Start()
{
    for(auto& component : components)
    {
        component->Start();
    }
}
void Actor::Update()
{
    for(auto& component : components)
    {
        component->Update();
    }
}

void Actor::RenderUpdate()
{
    for(auto& component : components)
    {
        component->RenderUpdate();
    }
}

// collider event for entered
void Actor::SetColiderEvent_Enter(Entity* ac)
{
    std::cout << "Actor::SetColiderEvent_Enter() begin " << std::endl;
    std::vector<std::shared_ptr<Script>> scripts;

    for(auto& c : components)
    {
        if(dynamic_pointer_cast<Script>(c))
        {
            scripts.push_back(dynamic_pointer_cast<Script>(c));
        }
    }


    for(auto& c : scripts)
    {
        c->onColliderEnter(ac);
    }


}
