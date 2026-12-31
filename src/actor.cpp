#include "actor.hpp"
#include "components/script.hpp"
#include "components/component.hpp"
#include "components/sprite_renderer.hpp"

#include "entity.hpp"
#include <memory>

// INFO: ####################################################################
// INFO: Actor
// INFO: ####################################################################

void Actor::Init()
{

}

Actor::Actor() : Entity(Type::Actor)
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


void Actor::OnColliderEnter(Entity *other)
{
    for(auto& component : components)
    {
        if(auto* script = dynamic_cast<Script*>(component.get()))
        {
            script->OnColliderEnter(other);
        }
    }
}

void Actor::OnColliderStay(Entity *other)
{

}

void Actor::OnColliderEnd(Entity *other)
{
    for(auto& component : components)
    {
        if(auto* script = dynamic_cast<Script*>(component.get()))
        {
            script->OnColliderEnd(other);
        }
    }
}

void Actor::OnTriggerEnter(Entity *other)
{
    for(auto& component : components)
    {
        if(auto* script = dynamic_cast<Script*>(component.get()))
        {
            script->OnTriggerEnter(other);
        }
    }
}

void Actor::OnTriggerStay(Entity *other)
{

}

void Actor::OnTriggerEnd(Entity *other)
{
    for(auto& component : components)
    {
        if(auto* script = dynamic_cast<Script*>(component.get()))
        {
            script->OnTriggerEnd(other);
        }
    }
}
