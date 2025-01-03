#pragma once
#include <vector>
#include <glad/glad.h>

struct StutterVertexBufferLayoutElement
{
	unsigned int type;
	unsigned int count;
	bool normalized;

	static unsigned int GLTypeToSize(const int InGLType)
	{
		switch(InGLType)
		{
			case GL_FLOAT:
				return sizeof(GLint);
			case GL_UNSIGNED_INT:
				return sizeof(GLuint);
			case GL_UNSIGNED_BYTE:
				return sizeof(GLubyte);
			default:
				return 0;
		}
	}
};

class StutterVertexBufferLayout
{
public:
	StutterVertexBufferLayout()
		: Stride(0) {}

	template<typename T>
	void Push(int InCount)
	{
		static_assert(false);
	}

	template<>
	void Push<float>(int InCount)
	{
		Elements.emplace_back(GL_FLOAT, InCount, false);
		Stride += InCount * StutterVertexBufferLayoutElement::GLTypeToSize(GL_FLOAT);
	}

	template<>
	void Push<unsigned int>(int InCount)
	{
		Elements.emplace_back(GL_UNSIGNED_INT, InCount, false);
		Stride += InCount * StutterVertexBufferLayoutElement::GLTypeToSize(GL_UNSIGNED_INT);

	}

	template<>
	void Push<unsigned char>(int InCount)
	{
		Elements.emplace_back(GL_UNSIGNED_BYTE, InCount, false);
		Stride += InCount * StutterVertexBufferLayoutElement::GLTypeToSize(GL_UNSIGNED_BYTE);

	}

	const std::vector<StutterVertexBufferLayoutElement>& GetElements() const { return Elements; }
	unsigned int GetStride() const { return Stride; }

private:
	std::vector<StutterVertexBufferLayoutElement> Elements;
	unsigned int Stride;
};

