#ifndef RAY_H
#define RAY_H

#include <glm/glm.hpp>

class Ray {
public:
	Ray() {}
	Ray(const glm::vec3& origin, const glm::vec3& direction) : Origin(origin), Direction(direction) {}
	const glm::vec3& origin() const { return Origin; }
	const glm::vec3& direction() const { return Direction; }
	glm::vec3 at(float t) const {
		return Origin + Direction * t;
	}
private:
	glm::vec3 Origin, Direction;
};

#endif