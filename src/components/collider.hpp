#ifndef ___COLLIDER_HPP___
#define ___COLLIDER_HPP___

#include "component.hpp"

class Actor;
// INFO: ####################################################################
// INFO: Collider
// INFO: ####################################################################

class Collider : public Component
{
public:




    inline static b2WorldId worldID;
    inline static b2WorldDef worldDef;

    b2BodyDef bodyDef;
    b2BodyId bodyID;
    b2ShapeId shapeID;
    b2ShapeDef shapeDef;

    static void Init();

    virtual void Start()override = 0;
    virtual void Update()override = 0;

    static void WorldUpdate();

    glm::vec2 getPosition()const;

    Collider(Actor *a);
    virtual ~Collider() = default;


    void SetTrigger_Enable();

};

#endif
