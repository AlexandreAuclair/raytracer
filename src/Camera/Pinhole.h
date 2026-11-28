#ifndef PINHOLE_H
#define PINHOLE_H

#include "./Camera.h"

class Pinhole : public Camera {
public:
    Pinhole() : m_d(100.0), m_zoom(1.0) {}
    Pinhole(const Pinhole& ph) : Camera(ph),
        m_d(ph.m_d),
        m_zoom(ph.m_zoom)
    {
    }
    ~Pinhole(){}

    Pinhole& operator=(const Pinhole& ph) {
        if (this == &ph) return *this;

        Camera::operator=(ph);
        m_d = ph.m_d;
        m_zoom = ph.m_zoom;

        return *this;
    }

    void setViewPlaneDistance(double dist) {
        m_d = dist;
    }
    void setZoom(double zoom) {
        m_zoom = zoom;
    }

    virtual void renderScene(const std::shared_ptr<World> pWorld,
        const std::string& filename) const override;

private:
    Vector getRayDirection(const Point& p) const;

    double m_d;     // distance au plan image
    double m_zoom;  // zoom
};

#endif