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
    virtual void OnCollisionEnter(Entity *other);


};



#endif
