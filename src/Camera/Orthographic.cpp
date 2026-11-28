#include "./Orthographic.h"

#include "../Tracer.h"

void Orthographic::renderScene(const std::shared_ptr<World> pWorld, const std::string& filename) const {
	RGBColor color;
	ViewPlane vp(pWorld->m_vp);
	Ray ray;
	double x, y;
	Point sample;

	Image img(vp.m_xRes, vp.m_yRes);

	vp.m_s /= m_zoom;
	ray.m_d = m_direction;

	for (int j = 0; j < vp.m_yRes; ++j) {
		for (int i = 0; i < vp.m_xRes; ++i) {
			color = RGBColor(0.0,0.0,0.0);
			for (int s = 0; s < vp.m_nbSamples; ++s) {
				sample = vp.m_pSampler->sampleUnitSquare();
				x = vp.m_s * (i - 0.5 * vp.m_xRes + sample.x());
				y = vp.m_s * (j - 0.5 * vp.m_yRes + sample.y());

				ray.m_o = Point(x, y, m_d);
				color += pWorld->m_pTracer->traceRay(ray) / vp.m_nbSamples;
			}
			img(i, j) = color * 255;
		}
	}
	img.save(filename.c_str());
	img.savePNG(filename.c_str());
}