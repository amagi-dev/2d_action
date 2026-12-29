#include "actor.hpp"
#include "components/component.hpp"
#include "components/sprite_renderer.hpp"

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
