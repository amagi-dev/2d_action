#ifndef ___BOX_COLLIDER_HPP___
#define ___BOX_COLLIDER_HPP___

#include "collider.hpp"

// INFO: ####################################################################
// INFO: Box Collider
// INFO: ####################################################################
class BoxCollider : public Collider
{
public:
    BoxCollider(Actor* a);
    ~BoxCollider() = default;
    virtual void Start()override;
    virtual void Update()override;

    b2Polygon shape;

    glm::vec2 offset = glm::vec2(0,0);  // from center
    glm::vec2 size = glm::vec2(0,0);    // from center helf


};


#endif
