#pragma once

#include "Definitions.h"
#include <string>

namespace th
{
	using TTextureID = std::string;

	class Texture final
	{
	public:
		Texture(const std::string& filepath, const TTextureID& id);
		~Texture() = default;

		int32 GetWidth() const { return m_Width; }
		int32 GetHeight() const { return m_Height; }
		const TTextureID& GetID() const { return m_ID; }
		const std::string& GetFilePath() const { return m_FilePath; }
		uint32 GetRenderID() const { return m_TextureID; }

	private:
		std::string m_FilePath;
		TTextureID m_ID;
		int32 m_Width, m_Height, m_NumChannels;
		uint32 m_TextureID;
	};
}