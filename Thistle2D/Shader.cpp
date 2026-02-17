#include "Shader.h"

#include "External/glad/glad.h"

#include <fstream>
#include <iostream>
#include <sstream>

th::Shader::Shader()
	: m_Name(""), m_ProgramId(0)
{
}

th::Shader::Shader(const char* _name)
	: m_Name(_name), m_ProgramId(0)
{
	const std::string name(m_Name);

	// extract source code of shaders into const char ptrs
	std::ifstream vsfile, fsfile;
	vsfile.open("./Assets/Shaders/" + name + ".vs");
	fsfile.open("./Assets/Shaders/" + name + ".fs");
	ASSERT(vsfile.good() && fsfile.good());

	std::stringstream vstream, fstream;
	vstream << vsfile.rdbuf();
	fstream << fsfile.rdbuf();

	const std::string vsTemp = vstream.str();
	const std::string fsTemp = fstream.str();
	const GLchar* vsSource = vsTemp.c_str();
	const GLchar* fsSource = fsTemp.c_str();

	// create vertex shader id
	const uint32 vertexShaderId = glCreateShader(GL_VERTEX_SHADER);
	ASSERT(vertexShaderId && "Failed to create vertex shader!");

	// get the vertex shader source code
	glShaderSource(vertexShaderId, 1, &vsSource, NULL);

	// compile the vertext shader code
	glCompileShader(vertexShaderId);

	// check compilation result
	int32 success;
	glGetShaderiv(vertexShaderId, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		char infoLog[512] = { 0 };
		glGetShaderInfoLog(vertexShaderId, 512, NULL, infoLog);
		std::cout << "Vertex shader compilation failed: " << std::endl;
		std::cout << infoLog << std::endl;
		ASSERT(false);
	}

	// create fragment shader
	const uint32 fragmentShaderId = glCreateShader(GL_FRAGMENT_SHADER);

	// get the fragment shader source code
	glShaderSource(fragmentShaderId, 1, &fsSource, NULL);

	// compile the fragment shader
	glCompileShader(fragmentShaderId);

	// check compilation result
	glGetShaderiv(fragmentShaderId, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		char infoLog[512] = { 0 };
		glGetShaderInfoLog(fragmentShaderId, 512, NULL, infoLog);
		std::cout << "Fragment shader compilation failed: " << std::endl;
		std::cout << infoLog << std::endl;
		ASSERT(false);
	}

	// create the shader program
	m_ProgramId = glCreateProgram();
	ASSERT(m_ProgramId && "Failed to create shader program!");
	if (!m_ProgramId)
		return;

	// attach the vertex and fragment shaders
	glAttachShader(m_ProgramId, vertexShaderId);
	glAttachShader(m_ProgramId, fragmentShaderId);

	// link the shader program
	glLinkProgram(m_ProgramId);

	// check link status
	glGetProgramiv(m_ProgramId, GL_LINK_STATUS, &success);
	if (!success)
	{
		char infoLog[512] = { 0 };
		glGetProgramInfoLog(m_ProgramId, 512, NULL, infoLog);
		std::cout << "Shader link failed: " << std::endl;
		std::cout << infoLog << std::endl;
		ASSERT(false);
	}

	// delete the created shaders
	glDeleteShader(vertexShaderId);
	glDeleteShader(fragmentShaderId);
}

void th::Shader::Use() const
{
	glUseProgram(m_ProgramId);
}

uint32 th::Shader::GetProgramId() const
{
	return m_ProgramId;
}

const char* th::Shader::GetName() const
{
	return m_Name;
}

bool th::Shader::Valid() const
{
	return m_Name && m_ProgramId;
}

void th::Shader::SetBool(const std::string& name, bool value) const
{
	glUniform1i(glGetUniformLocation(m_ProgramId, name.c_str()), int32(value));
}

void th::Shader::SetInt(const std::string& name, int32 value) const
{
	glUniform1i(glGetUniformLocation(m_ProgramId, name.c_str()), value);
}

void th::Shader::SetFloat(const std::string& name, float value) const
{
	glUniform1f(glGetUniformLocation(m_ProgramId, name.c_str()), value);
}

void th::Shader::SetVector2(const std::string& name, const vec2& value) const
{
	glUniform2f(glGetUniformLocation(m_ProgramId, name.c_str()), value.x, value.y);
}

void th::Shader::SetVector3(const std::string& name, const vec3& value) const
{
	glUniform3f(glGetUniformLocation(m_ProgramId, name.c_str()), value.x, value.y, value.z);
}

void th::Shader::SetVector4(const std::string& name, const vec4& value) const
{
	glUniform4f(glGetUniformLocation(m_ProgramId, name.c_str()), value.x, value.y, value.z, value.w);
}

void th::Shader::SetMatrix3(const std::string& name, const mat3& value) const
{
	glUniformMatrix3fv(glGetUniformLocation(m_ProgramId, name.c_str()), 1, GL_FALSE, &(value[0][0]));
}

void th::Shader::SetMatrix4(const std::string& name, const mat4& value) const
{
	glUniformMatrix4fv(glGetUniformLocation(m_ProgramId, name.c_str()), 1, GL_FALSE, &(value[0][0]));
}

void th::Shader::SetIntArray(const std::string& name, int32 count, const int32* data) const
{
	glUniform1iv(glGetUniformLocation(m_ProgramId, name.c_str()), count, data);
}
