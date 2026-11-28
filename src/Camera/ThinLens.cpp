#include "./ThinLens.h"

#include "../Tracer.h"

Vector ThinLens::getRayDirection(const Point& p, const Point& lens) const {
    // direction from camera center to pixel (as in pinhole)
    Vector dir = (m_u * p.x()) + (m_v * p.y()) - (m_w * m_d);

    dir.normalize();

    // compute focal point
    Point focalPoint = m_center + dir * (m_focalDistance / m_d);

    // ray goes from lens point to focal point
    return (focalPoint - (m_center + m_u * lens.x() + m_v * lens.y())).normalize();
}

void ThinLens::renderScene(const std::shared_ptr<World> world, const std::string& filename) const {

    ViewPlane vp(world->m_vp);
    Ray ray;
    RGBColor L;
    Image img(vp.m_xRes, vp.m_yRes);

    for (int y = 0; y < vp.m_yRes; ++y) {
        for (int x = 0; x < vp.m_xRes; ++x) {

            L = RGBColor(0, 0, 0);

            for (int s = 0; s < vp.m_nbSamples; ++s) {

                // pixel sample
                Point sp = vp.m_pSampler->sampleUnitSquare();
                double px = vp.m_s * (x - 0.5 * vp.m_xRes + sp.x());
                double py = vp.m_s * (y - 0.5 * vp.m_yRes + sp.y());
                Point p(px, py, -m_d);

                // lens sample (disk!)
                Point lp = vp.m_pSampler->sampleUnitDisk();
                Point lens(lp.x() * m_lensR, lp.y() * m_lensR, 0);

                ray.m_o = m_center + (m_u * lens.x()) + (m_v * lens.y());
                ray.m_d = getRayDirection(p, lens);

                L += world->m_pTracer->traceRay(ray);
            }

            img(x, y) = (L / vp.m_nbSamples) * 255;
        }
    }

    img.save(filename.c_str());
    img.savePNG(filename.c_str());
}
