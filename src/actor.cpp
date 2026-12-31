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

Actor::Actor() : Entity(Entity::Type::Actor)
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


void Actor::OnCollisionEnter(Entity *other)
{
    for (auto& component : components)
    {
        if (auto* script = dynamic_cast<Script*>(component.get()))
        {
            script->OnCollisionEnter(other);
        }
    }
}

