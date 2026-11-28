#ifndef THINLENS_H
#define THINLENS_H

#include "Camera.h"

class ThinLens : public Camera {
public:
    ThinLens() : m_d(500), m_focalDistance(500), m_lensR(1.0) {}
    ThinLens(const ThinLens& other) : Camera(other),
        m_d(other.m_d),
        m_focalDistance(other.m_focalDistance),
        m_lensR(other.m_lensR)
    {
    }
    ~ThinLens(){}

    ThinLens& operator=(const ThinLens& other) {
        if (this == &other) return *this;

        Camera::operator=(other);
        m_d = other.m_d;
        m_focalDistance = other.m_focalDistance;
        m_lensR = other.m_lensR;

        return *this;
    }

    void setViewPlaneDistance(double d) {
        m_d = d;
    }
    void setFocalDistance(double f) {
        m_focalDistance = f;
    }
    void setLensRadius(double r) {
        m_lensR = r;
    }

    virtual void renderScene(const std::shared_ptr<World> world,
        const std::string& filename) const override;

private:
    Vector getRayDirection(const Point& p, const Point& lens) const;

    double m_d;       // distance oeil -> view plane
    double m_focalDistance;       // distance oeil -> focal plane
    double m_lensR;   // radius of lens
};

#endif