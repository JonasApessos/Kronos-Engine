#pragma once

#include <iostream>
#include <vector>

#include "glm/glm.hpp"

#include "Primitives.h"

using std::string, std::hash, std::to_string, std::vector;

using glm::vec3, glm::mat4;

using Kronos::Primitives::uint64;

class ObjectBase
{
public:
    string sName;

    ObjectBase();

    inline void SetName(string const& IN_sName);

    constexpr inline uint64 GetHash() const; //!< Get Hash ID of object, this will be changed in the future
    inline string GetName() const;

    bool SetParent(ObjectBase* IN_rBase);

    bool AddChild(ObjectBase* IN_rBase);
    bool AddChildren(vector<ObjectBase*>* IN_rBaseList);

protected:

private:

    static uint64 iID;
    const uint64 iHash;

    ObjectBase* rParent = nullptr;

    vector<ObjectBase*> rChildren;
};

inline void ObjectBase::SetName(string const& IN_sName) { sName=IN_sName; }

constexpr inline uint64 ObjectBase::GetHash() const { return iHash; }
inline string ObjectBase::GetName() const { return sName; }

class Object3D : public ObjectBase
{
public:
    Object3D();

    inline void SetPosition(vec3 const& IN_rPos) noexcept;
    inline void SetPosition(float IN_fPosX, float IN_fPosY, float IN_fPosZ) noexcept;
    inline void SetPosition(float IN_fVal) noexcept;

    inline void SetRotation(vec3 const& IN_rRotation) noexcept;
    inline void SetRotation(float IN_fRotX, float IN_fRotY, float IN_fRotZ) noexcept;
    inline void SetRotation(float IN_fVal) noexcept;

    inline void SetScale(vec3 const& IN_rScale) noexcept;
    inline void SetScale(float IN_fScaleX, float IN_fScaleY, float IN_fScaleZ) noexcept;
    inline void SetScale(float IN_fVal) noexcept;

    constexpr inline vec3 GetPosition() const noexcept;
    constexpr inline vec3 GetRotation() const noexcept;
    constexpr inline vec3 GetScale() const noexcept;

protected:

private:
    vec3 rPos;
    vec3 rRot;
    vec3 rScale;
    mat4 rBasis = mat4(1.0f);
};


inline void Object3D::SetPosition(vec3 const& IN_rPos) noexcept { rPos = IN_rPos; }
inline void Object3D::SetPosition(float IN_fPosX, float IN_fPosY, float IN_fPosZ) noexcept
{
    rPos.x = IN_fPosX;
    rPos.y = IN_fPosY;
    rPos.z = IN_fPosZ;
}

inline void Object3D::SetPosition(float IN_fVal) noexcept
{
    rPos.x = IN_fVal;
    rPos.y = IN_fVal;
    rPos.z = IN_fVal;
}

inline void Object3D::SetRotation(vec3 const& IN_rRot) noexcept { rRot = IN_rRot; }
inline void Object3D::SetRotation(float IN_fRotX, float IN_fRotY, float IN_fRotZ) noexcept
{
    rRot.x = IN_fRotX;
    rRot.y = IN_fRotY;
    rRot.z = IN_fRotZ;
}

inline void Object3D::SetRotation(float IN_fVal) noexcept
{
    rRot.x = IN_fVal;
    rRot.y = IN_fVal;
    rRot.z = IN_fVal;
}

inline void Object3D::SetScale(vec3 const& IN_rScale) noexcept { rScale = IN_rScale; }
inline void Object3D::SetScale(float IN_fScaleX, float IN_fScaleY, float IN_fScaleZ) noexcept
{
    rScale.x = IN_fScaleX;
    rScale.y = IN_fScaleY;
    rScale.z = IN_fScaleZ;
}

inline void Object3D::SetScale(float IN_fVal) noexcept
{
    rScale.x = IN_fVal;
    rScale.y = IN_fVal;
    rScale.z = IN_fVal;
}

constexpr inline vec3 Object3D::GetPosition() const noexcept { return rPos; }
constexpr inline vec3 Object3D::GetRotation() const noexcept { return rRot; }
constexpr inline vec3 Object3D::GetScale() const noexcept { return rScale; }
