#ifndef ___ENTITY_HPP___
#define ___ENTITY_HPP___


#include <type_traits>
class Entity
{
public:

    enum class Type
    {
        Actor = 0,
        Tile = 1,
        None = 99,
    };

protected:
public:

    const Type type;
    Entity(Type t) : type(t)
    {

    };

    virtual ~Entity() = default;

    virtual void OnColliderEnter(Entity *other){   };
    virtual void OnColliderStay(Entity *other){   };
    virtual void OnColliderEnd(Entity *other){   };

    virtual void OnTriggerEnter(Entity *other){   };
    virtual void OnTriggerStay(Entity *other){   };
    virtual void OnTriggerEnd(Entity *other){   };


};




#endif
