#include "create.hpp"


#include "components/circle_collider.hpp"
#include "screen.hpp"

#include "components/transform.hpp"
#include "components/circle_collider.hpp"
#include "components/sprite_renderer.hpp"
#include "components/character_movement.hpp"


#include "scripts/player_controller.hpp"

void CreatePlayer(Actor *actor,glm::vec2 pos)
{
    actor->AddComponent<Transform>()->position = pos * glm::vec2(CELL_SCALE,CELL_SCALE);
    actor->AddComponent<CircleCollider>();
    actor->AddComponent<SpriteRenderer>();
    actor->AddComponent<CharacterMovement>();


    actor->AddComponent<PlayerController>();
    std::cout<<"CreatePlayer() actor created"<<std::endl;
}
