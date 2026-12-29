#ifndef ___CIRCLE_COLLIDER_HPP___
#define ___CIRCLE_COLLIDER_HPP___

#include "collider.hpp"

// INFO: ####################################################################
// INFO: Circle Collider
// INFO: ####################################################################
class CircleCollider : public Collider
{
public:

    CircleCollider(Actor* a);
    ~CircleCollider() = default;
    virtual void Start()override;
    virtual void Update()override;

    b2Circle circle;
};

#endif
