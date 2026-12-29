#include "renderer.hpp"

// INFO: ####################################################################
// INFO: Renderer
// INFO: ####################################################################
Renderer::Renderer(Actor* a) : Component(a)
{

}

void Renderer::Init()
{
    LoadTexture("asset/sprite.png");
    LoadTexture("asset/enemy.png");
    LoadTexture("asset/enemy_fly.png");
    LoadTexture("asset/player.png");
}


