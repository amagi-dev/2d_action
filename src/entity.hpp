#ifndef ___ENTITY_HPP___
#define ___ENTITY_HPP___


#include <type_traits>
class Entity
{
public:

    enum class Type
    {
        Actor,
        Tile,
        None,
    };

protected:
public:

    const Type type;
    Entity(Type t) : type(t)
    {

    };

    virtual ~Entity() = default;

    virtual void OnCollisionEnter(Entity *other){   };
};




#endif
