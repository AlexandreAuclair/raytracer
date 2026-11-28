#include "./MatteT.h"
#include "../World.h"
#include "../Ray.h"

#include <glm/glm.hpp>

MatteT::MatteT() {
    m_textureDiffuseBRDF = std::make_shared<TextureDiffuse>();
}

RGBColor MatteT::shade(Intersection& inter) const {
    RGBColor L(0, 0, 0);

    Vector wo = -inter.m_ray.m_d.normalize();


    for (auto& light : inter.m_world.m_Lights) {

        Point lightPos = light->getPosition();
        Point shadowOrigin = inter.hitPoint + inter.normal * 1e-4;
        glm::dvec3 wi = light->getDirection(inter).toGlm();
        glm::dvec3 N = inter.normal.normalize().toGlm();
        double tLightMin = 1e-4;
        double tLightMax = (lightPos - shadowOrigin).norm();
        double ndotwi = glm::dot(N, wi);

        if (ndotwi > 0.0) {

            // For shadow ray, compute direction from shadowOrigin to light (sa distance diffère très légèrement)
            glm::dvec3 toLightFromShadow = lightPos.toGlm() - shadowOrigin.toGlm();
            double distShadowToLight = glm::length(toLightFromShadow);
            glm::dvec3 L_forShadow = toLightFromShadow / (distShadowToLight > 0.0 ? distShadowToLight : 1.0);
            // Shadow ray
            Ray shadowRay;
            shadowRay.m_o = shadowOrigin;
            shadowRay.m_d = wi;
            shadowRay.m_mint = tLightMin;
            shadowRay.m_maxt = tLightMax;

            double tShadow;
            Intersection interShadow(inter.m_world);

            bool blocked = inter.m_world.m_accel->intersect(shadowRay, tShadow, interShadow);

            // tShadow is distance along shadowRay from shadowOrigin; compare to distShadowToLight
            if (blocked && tShadow < distShadowToLight) {
                continue; // light blocked
            }

            RGBColor diffuse = m_textureDiffuseBRDF->f(inter, wi, wo);
            RGBColor Li = light->getRadiance(inter);

            L += diffuse * Li * ndotwi;

        }
    }

    return L;
}