#include "Camera.h"

Camera::Camera(const glm::vec3& pos, const glm::vec3& up, const glm::vec3& front) : cameraPos(pos), cameraUp(up), cameraFront(front)
{
	view = glm::lookAt(pos, front, up);

    float fov = glm::radians(45.0f);
    float aspect = 1270.0f / 800.0f; 
    float nearPlane = 0.1f;
    float farPlane = 100.0f;

    proj = glm::perspective(fov, aspect, nearPlane, farPlane);
}

void Camera::updateMatrices()
{
    view = glm::lookAt(cameraPos, cameraFront, cameraUp);
    
    float fov = glm::radians(45.0f);
    float aspect = 1270.0f / 800.0f;
    float nearPlane = 0.1f;
    float farPlane = 100.0f;

    proj = glm::perspective(fov, aspect, nearPlane, farPlane);
}

const glm::mat4& Camera::getView() const
{
    return view;
}

const glm::mat4& Camera::getProj() const
{
    return proj;
}

void Camera::setPos(const glm::vec3& position)
{
    cameraPos = position;
}

void Camera::setUp(const glm::vec3& up)
{
    cameraUp = up;
}

void Camera::setFront(const glm::vec3& front)
{
    cameraFront = front;
}

const glm::vec3& Camera::getPosition() const
{
    return cameraPos;
}

const glm::vec3& Camera::getUp() const 
{
    return cameraUp;
}

const glm::vec3& Camera::getFront() const
{
    return cameraFront;
}