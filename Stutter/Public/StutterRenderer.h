#pragma once
#include "StutterElementBufferObject.h"
#include "StutterShader.h"
#include "StutterVertexArrayObject.h"

class StutterRenderer
{
public:
	void Clear();
	void Draw(const StutterVertexArrayObject& InVertexArrayObject, const StutterElementBufferObject& InElementBufferObject, const StutterShader& InShader);
};

