#ifndef RANDOM_SAMPLER_H
#define RANDOM_SAMPLER_H

#include "Sampler.h"
#include <random>

class RandomSampler : public Sampler {
public:
	RandomSampler(int n=1) : Sampler(n) {}
	~RandomSampler() {}

	void generateSamples() override {
        samples.clear();
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<double> dist(0.0, 1.0);

        for (int i = 0; i < m_numSamples; i++) {
            double x = dist(gen);
            double y = dist(gen);
            samples.emplace_back(x, y);
        }
	}
};

#endif