#pragma once

#include <iostream>
#include <GL/glew.h>
#include "UploadCommand.h"

class Buffers
{
private:
	GLuint VAO, VBO, IBO;
	UploadCommand& command;
public:
	Buffers(UploadCommand& command);
	void bind() const;
	GLuint getID() const;
	void draw() const;
	~Buffers();
};

