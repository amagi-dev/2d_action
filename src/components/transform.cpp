#include "transform.hpp"
#include "collider.hpp"
#include "../actor.hpp"


// INFO: ####################################################################
// INFO: Transform
// INFO: ####################################################################
Transform::Transform(Actor* a) : Component(a)
{

}

void Transform::Start()
{
    // std::cout << "Transform::Start()" << std::endl;
}

void Transform::Update()
{
    position = actor->GetComponent<Collider>()->getPosition();
}
