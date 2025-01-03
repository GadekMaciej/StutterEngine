#shader_vertex
#version 330 core
layout (location = 0) in vec3 position;
layout (location = 1) in vec2 TexCoord;
uniform mat4 CameraMatrix;
out vec2 v_texCoord;
void main()
{
   gl_Position = CameraMatrix * vec4(position.x, position.y, position.z, 1.0);
   v_texCoord = TexCoord;
}

#shader_fragment
#version 330 core
in vec2 v_texCoord;
out vec4 FragColor;
uniform vec4 U_Color;
uniform sampler2D U_Texture;
void main()
{
	vec4 texColor = texture(U_Texture, v_texCoord);
	FragColor = texColor;
}