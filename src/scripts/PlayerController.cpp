// #include "PlayerController.hpp"
//
//
//
// #include "../entities.hpp"
// PlayerController::PlayerController(Actor* a) : Component(a)
// {
//
// }
//
//
// void PlayerController::Start()
// {
//     movement = actor->GetComponent<CharacterMovement>();
//     transform = actor->GetComponent<Transform>();
//     actor->GetComponent<SpriteRenderer>()->SetTexture("asset/player.png");
//
//
//
// }
//
// void PlayerController::Update()
// {
//
//
//         // std::cout << transform->position.y << std::endl;
//
//     float speed = 20;
//
//
//     glm::vec2 move = glm::vec2(0.0f,0.0f);
//     move.y = 9.8f;
//
//     if(ray::IsKeyDown(ray::KEY_D))
//     {
//         move.x = speed;
//         // std::cout << "PlayerController::Update() KEY_D" << std::endl;
//     }
//     else if(ray::IsKeyDown(ray::KEY_A))
//     {
//         move.x = -speed;
//         // std::cout << "PlayerController::Update() KEY_A" << std::endl;
//     }
//
//     movement->velocity = move;
//
// }
