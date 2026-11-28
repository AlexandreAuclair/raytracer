#include "Phong.h"

#include "../World.h"

#include <glm/glm.hpp>

RGBColor Phong::shade(Intersection& inter) const {
    RGBColor L(0.0, 0.0, 0.0);

    // wo = direction vers le rendu (opposé au rayon incident)
    Vector wo = (-inter.m_ray.m_d).normalize();

    // Pour chaque lumière
    for (auto& light : inter.m_world.m_Lights) {

        Point lightPos = light->getPosition();
        Vector wi = light->getDirection(inter).normalize();
        double ndotwi = glm::dot(inter.normal.normalize().toGlm(), wi.toGlm());

        if (ndotwi > 0.0) {

            //--------------------------
            // SHADOW RAY
            //--------------------------
            Point shadowOrigin = inter.hitPoint + inter.normal.normalize() * 1e-6;
            Vector toLight = (lightPos - shadowOrigin);
            double distToLight = toLight.norm();
            Vector shadowDir = toLight / distToLight;

            Ray shadowRay(shadowOrigin, shadowDir);

            Intersection interShadow(inter.m_world);
            double tShadow = 0.0;

            bool blocked = inter.m_world.m_accel->intersect(shadowRay, tShadow, interShadow);

            if (blocked && tShadow < distToLight)
                continue; // ombre

            //--------------------------
            // DIFFUSE
            //--------------------------
            RGBColor diffuse = m_diffuseBRDF->f(inter, wi, wo);

            //--------------------------
            // SPECULAR (Phong lustré)
            //--------------------------
            RGBColor spec = m_glossySpecularBRDF->f(inter, wi, wo);

            //--------------------------
            // Intensité lumière
            //--------------------------
            RGBColor Li = light->getRadiance(inter);

            //--------------------------
            // Phong final
            //--------------------------
            L += (diffuse + spec) * Li * ndotwi;
        }
    }

    return L;
}


Phong::Phong() {
    m_diffuseBRDF = std::make_shared<PerfectDiffuse>();
    m_glossySpecularBRDF = std::make_shared<GlossySpecular>();
}

void Phong::setKd(double kd) {
    m_diffuseBRDF->setCoeff(kd);
}

void Phong::setCd(const RGBColor& cd) {
    m_diffuseBRDF->setColor(cd);
}

void Phong::setKs(double ks) {
    m_glossySpecularBRDF->setCoeff(ks);
}

void Phong::setExponent(double exp) {
    m_glossySpecularBRDF->setExponent(exp);
}