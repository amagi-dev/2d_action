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
    parent = nullptr;
}

Actor::Actor(Actor *pa) : Entity(Type::Actor),parent(pa)
{
    // std::cout<<"dddd    "<< pa<<std::endl;
}


void Actor::Start()
{
    for(auto& component : components)
    {
        component->Start();
    }

    // std::cout<<"start() "<<parent<<std::endl;

    for(auto& child : childs)
    {
        child->Start();
    }
}

void Actor::Update()
{

    // std::cout<<"actor::update start"<<std::endl;
    for(auto& component : components)
    {
        component->Update();
    }

    // std::cout<<"actor::update end"<<std::endl;
    // std::cout<<"World step() start"<<std::endl;
    for(auto& child : childs)
    {
        child->Update();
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
