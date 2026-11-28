#include "Intersection.h"
#include "World.h"
#include "Light/PointLight.h"
#include "Ray.h"
#include <algorithm>

RGBColor Intersection::computeLighting() const
{
    RGBColor finalColor(0, 0, 0);

    for (auto& light : m_world.m_Lights)
    {
        Point lightPos = light->getPosition();

        // shadow origin
        Point shadowOrigin = hitPoint + normal.normalize();

        // direction du hit de light
        glm::dvec3 toLightFromHit = lightPos.toGlm() - hitPoint.toGlm();
        double distHitToLight = glm::length(toLightFromHit);
        glm::dvec3 L_fromHit = toLightFromHit / (distHitToLight > 0.0 ? distHitToLight : 1.0);

        glm::dvec3 N = normal.toGlm();
        double ndotl = glm::dot(N, L_fromHit);
        if (ndotl <= 0.0) continue; // derrière la surface, pas de contribution

        // For shadow ray, compute direction from shadowOrigin to light (sa distance diffère très légèrement)
        glm::dvec3 toLightFromShadow = lightPos.toGlm() - shadowOrigin.toGlm();
        double distShadowToLight = glm::length(toLightFromShadow);
        glm::dvec3 L_forShadow = toLightFromShadow / (distShadowToLight > 0.0 ? distShadowToLight : 1.0);

        // Shadow ray
        Ray shadowRay;
        shadowRay.m_o = shadowOrigin;
        shadowRay.m_d = Vector(L_forShadow);

        double tShadow;
        Intersection interShadow(m_world);

        bool blocked = m_world.m_accel->intersect(shadowRay, tShadow, interShadow);

        // tShadow is distance along shadowRay from shadowOrigin; compare to distShadowToLight
        if (blocked && tShadow < distShadowToLight) {
            continue; // light blocked
        }

        // Light visible: compute contribution
        RGBColor Li = light->getRadiance(*this);
        RGBColor Ci = color;                     

        
        RGBColor contrib = (Ci * Li) * ndotl; 
        finalColor += contrib;
    }

    return finalColor;
}
