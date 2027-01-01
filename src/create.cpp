#include "create.hpp"


#include "components/circle_collider.hpp"
#include "screen.hpp"

#include "components/transform.hpp"
#include "components/circle_collider.hpp"
#include "components/box_collider.hpp"
#include "components/sprite_renderer.hpp"
#include "components/character_movement.hpp"

#include "scripts/ground_check.hpp"
#include "scripts/player_controller.hpp"
// #include <memory>

static void CreateGroundCheck(Actor *actor,glm::vec2 pos)
{
    actor->AddComponent<Transform>()->position = pos + glm::vec2(0,0);
    BoxCollider *c = actor->AddComponent<BoxCollider>().get();
    c->size = glm::vec2((CELL_SCALED_SIZE * 0.5f) - (CELL_SCALED_SIZE * 0.99f),(CELL_SCALED_SIZE * 0.5f) + ( 0.9) );
    c->SetTrigger_Enable();

    actor->AddComponent<GroundCheck>();
}

void CreatePlayer(Actor *actor,glm::vec2 pos)
{
    actor->AddComponent<Transform>()->position = pos * glm::vec2(CELL_SCALE,CELL_SCALE);

    actor->AddComponent<CircleCollider>();
    actor->AddComponent<SpriteRenderer>();
    actor->AddComponent<CharacterMovement>();

    actor->AddComponent<PlayerController>();

    actor->AddChild();
    // CreateGroundCheck(actor->childs.back().get(),glm::vec2(pos.x,pos.y));
}
