#include "Matte.h"
#include "../World.h"
#include "../Ray.h"

#include <glm/glm.hpp>

Matte::Matte() {
    m_diffuseBRDF = std::make_shared<PerfectDiffuse>();
}

RGBColor Matte::shade(Intersection& inter) const {
    RGBColor L(0, 0, 0);

    Vector wo = -inter.m_ray.m_d.normalize();
    

    for (auto& light : inter.m_world.m_Lights) {

        Point lightPos = light->getPosition();
        Point shadowOrigin = inter.hitPoint + inter.normal.normalize();
        glm::dvec3 wi = light->getDirection(inter).normalize().toGlm();
        glm::dvec3 N = inter.normal.toGlm();
        double ndotwi = glm::dot(N,wi);

        if (ndotwi > 0.0) {

            // For shadow ray, compute direction from shadowOrigin to light (sa distance diffère très légèrement)
            glm::dvec3 toLightFromShadow = lightPos.toGlm() - shadowOrigin.toGlm();
            double distShadowToLight = glm::length(toLightFromShadow);
            glm::dvec3 L_forShadow = toLightFromShadow / (distShadowToLight > 0.0 ? distShadowToLight : 1.0);
            // Shadow ray
            Ray shadowRay;
            shadowRay.m_o = shadowOrigin;
            shadowRay.m_d = Vector(L_forShadow);

            double tShadow;
            Intersection interShadow(inter.m_world);

            bool blocked = inter.m_world.m_accel->intersect(shadowRay, tShadow, interShadow);

            // tShadow is distance along shadowRay from shadowOrigin; compare to distShadowToLight
            if (blocked && tShadow < distShadowToLight) {
                continue; // light blocked
            }

            RGBColor diffuse = m_diffuseBRDF->f(inter, wi, wo);
            RGBColor Li = light->getRadiance(inter);

            L += diffuse * Li * ndotwi;
            
        }
    }

    return L;
}