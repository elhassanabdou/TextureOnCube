#pragma once

#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera
{
private:
	glm::mat4 view, proj;
	glm::vec3 cameraPos = glm::vec3(0.f);
	glm::vec3 cameraFront = glm::vec3(0.f, 0.f, 1.f);
	glm::vec3 cameraUp = glm::vec3(0.f, 1.f, 0.f);
public:
	Camera(const glm::vec3& pos, const glm::vec3& up, const glm::vec3& front);
	Camera() = default;
	const glm::vec3& getPosition() const;
	const glm::vec3& getFront() const;
	const glm::vec3& getUp() const;
	void setPos(const glm::vec3& pos);
	void setFront(const glm::vec3& front);
	void setUp(const glm::vec3& up);
	const glm::mat4& getView() const;
	const glm::mat4& getProj() const;
	void updateMatrices();
};

