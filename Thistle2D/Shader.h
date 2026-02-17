#pragma once

#include "Definitions.h"
#include "Vec2.h"
#include "Matrix.h"
#include <string>

namespace th
{
	class Shader
	{
	public:
		Shader();
		Shader(const char* name);
		~Shader() = default;

		void Use() const;
		uint32 GetProgramId() const;
		const char* GetName() const;
		bool Valid() const;

		// utility uniform functions
		void SetBool(const std::string& name, bool value) const;
		void SetInt(const std::string& name, int32 value) const;
		void SetFloat(const std::string& name, float value) const;
		void SetVector2(const std::string& name, const vec2& value) const;
		void SetVector3(const std::string& name, const vec3& value) const;
		void SetVector4(const std::string& name, const vec4& value) const;
		void SetMatrix3(const std::string& name, const mat3& value) const;
		void SetMatrix4(const std::string& name, const mat4& value) const;
		void SetIntArray(const std::string& name, int32 count, const int32* data) const;

	private:
		const char* m_Name;
		uint32 m_ProgramId;
	};

}