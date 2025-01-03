#pragma once
#include <string>

class StutterTexture
{
public:
	StutterTexture(const std::string& InFilePath);

	void Bind(const unsigned int InTextureSlot = 0);
	void Unbind();

	~StutterTexture();

private:
	unsigned int ID;
	std::string FilePath;
	unsigned char* LocalBuffer;
	int Width;
	int Height;
	int BitsPerPixel;
};

