#include "Object.h"

uint64 ObjectBase::iID = 0;

ObjectBase::ObjectBase() :
sName("Object_"+to_string(iID)),
iHash(static_cast<uint64>(hash<string>{}(std::to_string(++iID)))) {}

bool ObjectBase::SetParent(ObjectBase* IN_pParent)
{
    if(IN_pParent != nullptr)
        rParent = IN_pParent;
    else
        return false;

    return true;
}

bool ObjectBase::AddChild(ObjectBase* IN_pBase)
{
    if(IN_pBase != nullptr)
        rChildren.push_back(IN_pBase);
    else
        return false;

    return true;
}

bool ObjectBase::AddChildren(vector<ObjectBase*>* IN_pList)
{
    if(IN_pList != nullptr)
    {
        rChildren.resize(rChildren.size() + IN_pList->size());

        rChildren.insert(rChildren.end(), IN_pList->begin(), IN_pList->end());
    }
    else
        return false;

    return true;
}

Object3D::Object3D() {}
