#ifndef FISHEYE_H
#define FISHEYE_H

#include "./Camera.h"

class FishEye : public Camera {
public:
    FishEye() : m_psiMax(180.0) {}
    ~FishEye() {}

    void setFOV(double angle) { m_psiMax = angle; }

    virtual void renderScene(const std::shared_ptr<World> world, const std::string& filename) const override;

private:
    Vector getRayDirection(const Point& p) const;

    double m_psiMax; // field of view (degrees)
};

#endif