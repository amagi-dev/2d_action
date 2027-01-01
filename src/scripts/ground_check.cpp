#include "ground_check.hpp"

#include "../actor.hpp"

#include "../components/box_collider.hpp"
#include "../entity.hpp"

void GroundCheck::Start()
{

}

GroundCheck::GroundCheck(Actor* a) : Script(a)
{

}

void GroundCheck::Update()
{
    // std::cout<<"void GroundCheck::Update() "<<std::endl;
}

void GroundCheck::OnTriggerEnter(Entity* other)
{

    std::cout << "ground_check: trigger enter" << std::endl;
    if(other->type == Entity::Type::Tile)
    {
        std::cout << "ground_check: trigger enter" << std::endl;
    }
}

void GroundCheck::OnTriggerEnd(Entity* other)
{
    if(other->type == Entity::Type::Tile)
    {
        std::cout << "ground_check: trigger END" << std::endl;
    }
}

void GroundCheck::OnColliderEnter(Entity* other)
{
    std::cout << "ground_check: Collider enter" << std::endl;
    if(other->type == Entity::Type::Tile)
    {
        std::cout << "ground_check: trigger END" << std::endl;
    }
}
