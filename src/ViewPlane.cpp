#include "ViewPlane.h"

ViewPlane::ViewPlane()
    : m_xRes(640), m_yRes(480), m_s(1.0), m_gamma(1.0), m_invGamma(1.0) {
}

void ViewPlane::setXRes(int a_xRes) {
    m_xRes = a_xRes;
}

void ViewPlane::setYRes(int a_yRes) {
    m_yRes = a_yRes;
}

void ViewPlane::setPixelSize(double a_pixelSize) {
    m_s = a_pixelSize;
}

void ViewPlane::setGamma(double a_gamma) {
    m_gamma = a_gamma;
    if (m_gamma != 0.0) {
        m_invGamma = 1.0 / m_gamma;
    }
    else {
        m_invGamma = 1.0; // fallback évite division par 0
    }
}

void ViewPlane::setSampler(Sampler* sampler) {
    m_pSampler = sampler;
}

void ViewPlane::setNbSamples(int nb) {
    m_nbSamples = nb;
}