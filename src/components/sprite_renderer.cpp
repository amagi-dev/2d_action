#include "sprite_renderer.hpp"

#include "transform.hpp"
#include "../screen.hpp"
#include "../actor.hpp"

// INFO: ####################################################################
// INFO: SpriteRenderer
// INFO: ####################################################################

SpriteRenderer::SpriteRenderer(Actor* a) : Renderer(a)
{
    texture = nullptr;
}

void SpriteRenderer::Start()
{
    SetTexture("asset/player.png");
    // SetTexture("asset/sprite.png");
    transform = actor->GetComponent<Transform>();
}

void SpriteRenderer::SetTexture(std::string filePath)
{
    texture = Renderer::GetTexture(filePath);
}

void SpriteRenderer::Update()
{
    assert(texture != nullptr && "Texture is nullptr");
}

void SpriteRenderer::RenderUpdate()
{
    // std::cout << "SpriteRenderer::RenderUpdate() begin "<< std::endl;
    // std::cout<<transform->position.y<<std::endl;

    ray::Rectangle src = (ray::Rectangle){(float)0.0f,(float)0.0f,(float)CELL_SIZE,(float)CELL_SIZE};
    ray::Rectangle dest = (ray::Rectangle){(float)((int)transform->position.x),(float)((int)transform->position.y),(float)CELL_SCALED_SIZE,(float)CELL_SCALED_SIZE};

    DrawTexturePro(*texture,src,dest,(ray::Vector2){0,0},0,ray::WHITE);

    // DrawCircle(transform->position.x + (CELL_SCALED_SIZE / 2.0f),transform->position.y + (CELL_SCALED_SIZE / 2.0f),CELL_SCALED_SIZE / 2.0f,ray::RED);
    // std::cout << b2Body_GetPosition(actor->GetComponent<CircleCollider>()->bodyID).y<< std::endl;
}

