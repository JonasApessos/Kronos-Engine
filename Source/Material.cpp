#include "Material.h"

MaterialBase::MaterialBase()
{

}

Material::Material()
{

}

void Material::Draw()
{
    pShader->Use();
}
