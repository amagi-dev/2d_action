#ifndef ___SCRIPT_HPP___
#define ___SCRIPT_HPP___

#include "component.hpp"
#include <memory>

class Actor;
class Entity;
class Script : public Component
{
public:

    Script(Actor* a);
    virtual ~Script() = default;

    virtual void Start() = 0;
    virtual void Update() = 0;

    virtual void OnColliderEnter(Entity *other);
    virtual void OnColliderStay(Entity *other);
    virtual void OnColliderEnd(Entity *other);

    virtual void OnTriggerEnter(Entity *other);
    virtual void OnTriggerStay(Entity *other);
    virtual void OnTriggerEnd(Entity *other);


};



#endif
