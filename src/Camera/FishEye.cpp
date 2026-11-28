#include "FishEye.h"

#include "../Tracer.h"

#include <glm/gtc/constants.hpp>

Vector FishEye::getRayDirection(const Point& p) const {
    double r = sqrt(p.x() * p.x() + p.y() * p.y());

    if (r > 1.0)
        return Vector(0, 0, 0);  // noir (rayon ignoré)

    double psiMaxRad = m_psiMax * glm::pi<double>() / 180.0;
    double psi = r * psiMaxRad;

    double phi = atan2(p.y(), p.x());

    double sinPsi = sin(psi);
    double cosPsi = cos(psi);

    Vector d = m_u * (sinPsi * cos(phi))
        + m_v * (sinPsi * sin(phi))
        - m_w * cosPsi;

    d.normalize();
    return d;
}

void FishEye::renderScene(const std::shared_ptr<World> world,
    const std::string& filename) const {

    ViewPlane vp(world->m_vp);
    Image img(vp.m_xRes, vp.m_yRes);
    Ray ray;
    RGBColor L;

    for (int y = 0; y < vp.m_yRes; ++y) {
        for (int x = 0; x < vp.m_xRes; ++x) {

            L = RGBColor(0, 0, 0);

            for (int s = 0; s < vp.m_nbSamples; ++s) {

                Point sp = vp.m_pSampler->sampleUnitSquare();

                // convert pixel to [-1,1]
                double px = 2.0 * (x + sp.x()) / vp.m_xRes - 1.0;
                double py = 2.0 * (y + sp.y()) / vp.m_yRes - 1.0;

                Point p(px, py, 0);

                // compute direction
                Vector d = getRayDirection(p);

                if (d.norm() > 0.0) {
                    ray.m_o = m_center;
                    ray.m_d = d;
                    L += world->m_pTracer->traceRay(ray);
                }
            }

            img(x, y) = (L / vp.m_nbSamples) * 255.0;
        }
    }

    img.save(filename.c_str());
    img.savePNG(filename.c_str());
}