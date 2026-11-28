#include "./Pinhole.h"

#include <glm/glm.hpp>
#include "../Tracer.h"

Vector Pinhole::getRayDirection(const Point& p) const {
    Vector dir = (m_u * p.x()) + (m_v * p.y()) - (m_w * m_d);
    return dir.normalize();
}

void Pinhole::renderScene(const std::shared_ptr<World> pWorld, const std::string& filename) const {
    ViewPlane vp = pWorld->m_vp;
    Image img(vp.m_xRes, vp.m_yRes);

    Ray ray;
    RGBColor color;
    Point sample;

    vp.m_s /= m_zoom;

    for (int j = 0; j < vp.m_yRes; j++) {
        for (int i = 0; i < vp.m_xRes; i++) {

            color = RGBColor(0, 0, 0);

            for (int s = 0; s < vp.m_nbSamples; s++) {

                sample = vp.m_pSampler->sampleUnitSquare();

                double x = vp.m_s * (i - 0.5 * vp.m_xRes + sample.x());
                double y = vp.m_s * (j - 0.5 * vp.m_yRes + sample.y());

                Point pp(x, y, 0.0);

                ray.m_o = m_center;
                ray.m_d = getRayDirection(pp);

                color += pWorld->m_pTracer->traceRay(ray);
            }

            color /= vp.m_nbSamples;
            img(i, j) = color * 255;
        }
    }

    img.save(filename.c_str());
    img.savePNG(filename.c_str());
}