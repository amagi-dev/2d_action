#include "create.hpp"


#include "components/circle_collider.hpp"
#include "screen.hpp"

#include "components/transform.hpp"
#include "components/circle_collider.hpp"
#include "components/box_collider.hpp"

#include "components/sprite_renderer.hpp"
#include "components/character_movement.hpp"


#include "scripts/player_controller.hpp"
#include <memory>


static void CreateGroundCheck(std::unique_ptr<Actor> actor,glm::vec2 pos)
{
    actor->AddComponent<Transform>()->position = pos + glm::vec2(0,0);
    actor->AddComponent<BoxCollider>();

}


void CreatePlayer(Actor *actor,glm::vec2 pos)
{
    actor->AddComponent<Transform>()->position = pos * glm::vec2(CELL_SCALE,CELL_SCALE);
    actor->AddComponent<CircleCollider>();
    actor->AddComponent<SpriteRenderer>();
    actor->AddComponent<CharacterMovement>();

    actor->AddComponent<PlayerController>();


    // actor->AddChild(std::make_unique<Actor>());
    // CreateGroundCheck(actor->getChilds()->back(),glm::vec2(pos.x,pos.y));
}
