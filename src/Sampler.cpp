#include "Sampler.h"



glm::dvec2 Sampler::mapToDisk(double u, double v)
{
    // Remap [0,1]^2 -> [-1,1]^2
    double x = 2.0 * u - 1.0;
    double y = 2.0 * v - 1.0;

    double r, theta;

    if (x == 0 && y == 0)
        return { 0, 0 };

    if (std::abs(x) > std::abs(y)) {
        r = x;
        theta = (glm::pi<double>() / 4.0) * (y / x);
    }
    else {
        r = y;
        theta = (glm::pi<double>() / 2.0) - (glm::pi<double>() / 4.0) * (x / y);
    }

    return { r * cos(theta), r * sin(theta) };
}

void Sampler::mapSamplesToHemisphere(double e)
{
    hemisphereSamples.clear();
    hemisphereSamples.reserve(m_numSamples);

    for (auto& p : samples) {
        double u = p.x;
        double v = p.y;

        double cosTheta = pow(1.0 - v, 1.0 / (e + 1));
        double sinTheta = sqrt(1 - cosTheta * cosTheta);
        double phi = 2 * glm::pi<double>() * u;

        hemisphereSamples.emplace_back(
            sinTheta * cos(phi),
            sinTheta * sin(phi),
            cosTheta
        );
    }
}

glm::dvec3 Sampler::sampleUnitHemisphere() {
    glm::dvec3 v = hemisphereSamples[m_index];
    m_index = (m_index + 1) % m_numSamples;
    return v;
}


Point Sampler::sampleUnitSquare() {
    if (samples.empty()) return Point(0.5, 0.5, 0.0);

    glm::dvec2 p = samples[m_index];
    m_index = (m_index + 1) % samples.size();
    return Point(p.x, p.y, 0.0);
}

Point Sampler::sampleUnitDisk() {
    if (samples.empty()) {
        std::cout << "ERROR: samples is EMPTY\n";
        return Point(0, 0, 0);
    }
    if (m_index >= samples.size() * 1000) {
        std::cout << "ERROR: sampler index exploded: " << m_index << "\n";
        m_index = 0;
    }

    auto s = samples[(m_index + 1) % samples.size()];
    auto d = mapToDisk(s.x, s.y);
    return Point(d.x, d.y, 0);
}
