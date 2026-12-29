#include "actor.hpp"
#include "components/component.hpp"

// INFO: ####################################################################
// INFO: Actor
// INFO: ####################################################################

void Actor::Init()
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
