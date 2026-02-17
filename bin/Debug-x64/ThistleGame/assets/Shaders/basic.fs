#version 440 core
out vec4 FragColor;

in vec2 texCoord;

uniform vec4 ourColor;
uniform sampler2D ourTexture;

void main()
{
	vec4 pixelColor = texture(ourTexture, texCoord) * ourColor;
	if(pixelColor.a < 0.01)
		discard;

	FragColor = pixelColor;
}
