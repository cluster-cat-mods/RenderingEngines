#version 400 core
out vec4 FragColor;
in vec3 fPos;
in vec3 fNor;
in vec2 uv;
uniform sampler2D sceneTexture;

vec4 color = vec4(0.4, 0.1, 0.4, 1);

void main()
{
   vec4 diffuse = texture(sceneTexture, uv);
   FragColor = diffuse * color;
}