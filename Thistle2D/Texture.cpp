#include "Texture.h"

#include "External/stb_image.h"
#include "External/glad/glad.h"

th::Texture::Texture(const std::string& filepath, const TTextureID& id)
	: m_FilePath(filepath)
	, m_ID(id)
{
	stbi_set_flip_vertically_on_load(true);
	unsigned char* data = stbi_load(filepath.c_str(), &m_Width, &m_Height, &m_NumChannels, 0);
	ASSERT(data && "wasn't able to load texture file!");
	if (!data)
		return;

	glGenTextures(1, &m_TextureID);
	glBindTexture(GL_TEXTURE_2D, m_TextureID);

	// set the texture wrapping/filtering options (on the currently bound texture object)
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	uint32 channelFormat = 0;
	if (m_NumChannels == 3)
	{
		channelFormat = GL_RGB;
	}
	else if (m_NumChannels == 4)
	{
		channelFormat = GL_RGBA;
	}

	ASSERT(channelFormat != 0);
	glTexImage2D(GL_TEXTURE_2D, 0, channelFormat, m_Width, m_Height, 0, channelFormat, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);

	stbi_image_free(data);
}
