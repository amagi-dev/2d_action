#ifndef ___ACTORS_HPP___
#define ___ACTORS_HPP___

#include "screen.hpp"
#include "scripts/PlayerController.hpp"

void CreateActor(const glm::vec2 p,Actor* actor)
{
    actor->AddComponent<Transform>()->position = p * glm::vec2(CELL_SCALE,CELL_SCALE);
    actor->AddComponent<CircleCollider>();
    actor->AddComponent<SpriteRenderer>();
    actor->AddComponent<CharacterMovement>();

    actor->AddComponent<PlayerController>();

    actor->tag = Tag::Player;
}


#endif



