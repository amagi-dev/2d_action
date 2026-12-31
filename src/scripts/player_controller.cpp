#include "player_controller.hpp"

#include "../components/sprite_renderer.hpp"
#include "../components/character_movement.hpp"
#include "../components/transform.hpp"

#include "../actor.hpp"
#include "../entity.hpp"

PlayerController::PlayerController(Actor* a) : Script(a)
{

}

void PlayerController::Start()
{
    movement = actor->GetComponent<CharacterMovement>();
    transform = actor->GetComponent<Transform>();
    actor->GetComponent<SpriteRenderer>()->SetTexture("asset/player.png");
}

void PlayerController::OnColliderEnter(Entity* other)
{
    if(other->type == Entity::Type::Tile)
    {
        std::cout << "player_controller: collider  enter" << std::endl;
    }
}

void PlayerController::OnColliderEnd(Entity* other)
{
    if(other->type == Entity::Type::Tile)
    {
        std::cout << "player_controller: collider  end" << std::endl;
    }
}

void PlayerController::OnTriggerEnter(Entity* other)
{
    if(other->type == Entity::Type::Tile)
    {
        std::cout << "player_controller: trigger enter" << std::endl;
    }
}



void PlayerController::OnTriggerEnd(Entity* other)
{
    if(other->type == Entity::Type::Tile)
    {
        std::cout << "player_controller: trigger end" << std::endl;
    }
}


void PlayerController::Update()
{
    float speed = 300;
    glm::vec2 move = glm::vec2(0.0f,0.0f);
    // move.y = 9.8f * 40;

    if(ray::IsKeyDown(ray::KEY_D))
    {
        move.x = speed;
    }
    else if(ray::IsKeyDown(ray::KEY_A))
    {
        move.x = -speed;
    }

    if(ray::IsKeyDown(ray::KEY_W))
    {
        move.y = -speed;
    }
    else if(ray::IsKeyDown(ray::KEY_S))
    {
        move.y = speed;
    }

    movement->velocity = move;
}
