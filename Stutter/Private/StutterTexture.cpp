#include "StutterTexture.h"

#include "stb/stb_image.h"
#include "StutterMacros.h"

StutterTexture::StutterTexture(const std::string& InFilePath)
	: ID(0), FilePath(InFilePath), LocalBuffer(nullptr), Width(0), Height(0), BitsPerPixel(0)
{
	stbi_set_flip_vertically_on_load(1);
	LocalBuffer = stbi_load(InFilePath.c_str(), &Width, &Height, &BitsPerPixel, 0);

	STUTTER_GL_CALL(glGenTextures(1, &ID))
	STUTTER_GL_CALL(glBindTexture(GL_TEXTURE_2D, ID))

	STUTTER_GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR))
	STUTTER_GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR))
	STUTTER_GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT))
	STUTTER_GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT))

	STUTTER_GL_CALL(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, Width, Height, 0, GL_RGBA, GL_UNSIGNED_BYTE, LocalBuffer))
	STUTTER_GL_CALL(glBindTexture(GL_TEXTURE_2D, 0))

	if (LocalBuffer)
	{
		stbi_image_free(LocalBuffer);
	}

}

void StutterTexture::Bind(const unsigned int InTextureSlot)
{
	STUTTER_GL_CALL(glActiveTexture(GL_TEXTURE0 + InTextureSlot))
	STUTTER_GL_CALL(glBindTexture(GL_TEXTURE_2D, ID))
}

void StutterTexture::Unbind()
{
	STUTTER_GL_CALL(glBindTexture(GL_TEXTURE_2D, 0))
}

StutterTexture::~StutterTexture()
{
	STUTTER_GL_CALL(glDeleteTextures(1, &ID))
}
