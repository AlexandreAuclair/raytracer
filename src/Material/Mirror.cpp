#include "Mirror.h"
#include "../Intersection.h"
#include "../World.h"
#include "../Whitted.h"

#include <glm/glm.hpp>

Mirror::Mirror()
{
    m_perfectSpecularBRDF = std::make_shared<PerfectSpecular>();
}

void Mirror::setKr(double a_kr)
{
    m_perfectSpecularBRDF->setCoeff(a_kr);
}

void Mirror::setCr(const RGBColor& a_cr)
{
    m_perfectSpecularBRDF->setColor(a_cr);
}

RGBColor Mirror::shade(Intersection& inter) const {

    // 1. Compute normal Phong illumination (base color)
    RGBColor L = Phong::shade(inter);

    // 2. Compute perfect reflection
    Vector wo = -inter.m_ray.m_d.normalize();
    Vector wi;

    // reflection BRDF
    RGBColor fr = m_perfectSpecularBRDF->fSample(inter, wi, wo);

    // reflected ray
    Ray reflectedRay;
    reflectedRay.m_o = inter.hitPoint + inter.normal * 1e-4;
    reflectedRay.m_d = -wi;
    reflectedRay.m_mint = 1e-4;
    reflectedRay.m_maxt = std::numeric_limits<double>::infinity();

    // recursion: trace reflected ray
    RGBColor returncolor = inter.m_world.m_pTracer->traceRay(reflectedRay, inter.depth + 1);
    L += fr * returncolor;

    return L;
}