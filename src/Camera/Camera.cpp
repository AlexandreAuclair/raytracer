#include "./Camera.h"

#include <glm/glm.hpp>

void Camera::buildCCS()
{
	m_w = m_center - m_lookAt;
	m_w = m_w.normalize();

	m_u = glm::cross(m_up.toGlm(), m_w.toGlm());
	m_u = m_u.normalize();

	m_v = glm::cross(m_w.toGlm(), m_u.toGlm());
}