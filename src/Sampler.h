#ifndef SAMPLER_H
#define SAMPLER_H

#include "./Point.h"

#include <algorithm>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

class Sampler {
public:
    Sampler(int numSamples) : m_numSamples(numSamples), m_index(0) {}
    virtual ~Sampler(){}
    virtual void generateSamples() = 0;

    Point sampleUnitSquare();
    glm::dvec3 sampleUnitHemisphere();

    glm::dvec2 mapToDisk(double u, double v);
    Point sampleUnitDisk();
    void mapSamplesToHemisphere(double e);

protected:
    int m_numSamples;
    int m_index;

    std::vector<glm::dvec2> samples;         // carré
    std::vector<glm::dvec3> hemisphereSamples; // demi-sphère
};
#endif