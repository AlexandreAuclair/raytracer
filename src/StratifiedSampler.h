#ifndef STRATIFIED_SAMPLER_H
#define STRATIFIED_SAMPLER_H

#include "Sampler.h"
#include <random>

class StratifiedSampler : public Sampler {
public:
	StratifiedSampler(int n=4) : Sampler(n) {}
	~StratifiedSampler() {}

	void generateSamples() override{
        samples.clear();

        int n = (int)std::sqrt(m_numSamples);
        if (n * n != m_numSamples)
            n = std::ceil(std::sqrt(m_numSamples));

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<double> dist(0.0, 1.0);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {

                double x = (i + dist(gen)) / n;
                double y = (j + dist(gen)) / n;

                samples.emplace_back(x, y);
            }
        }
	}

};

#endif
