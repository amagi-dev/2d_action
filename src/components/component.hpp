#ifndef ___COMPONENT_HPP___
#define ___COMPONENT_HPP___

// INFO: ####################################################################
// INFO: Component
// INFO: ####################################################################

class Actor;
class Component
{
public:
    Actor *actor;

    Component(Actor* a);

    virtual ~Component() = default;

    virtual void Start() = 0;
    virtual void Update() = 0;
    virtual void RenderUpdate(){    };
};

#endif
