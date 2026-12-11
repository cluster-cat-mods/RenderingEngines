#version 400 core
out vec4 FragColor;
in vec3 fPos;
in vec3 fNor;
in vec2 uv;
uniform sampler2D sceneTexture;

void main()
{
   vec4 diffuse = texture(sceneTexture, uv);
   diffuse.a = 1;

   float offset = 0.001;
   vec2 offsets[9] = vec2[](
      vec2(-offset, offset), vec2(0.0f, offset), vec2(offset, offset),
      vec2(-offset, 0.0f), vec2(0.0f, 0.0f), vec2( offset, 0.0f),
      vec2(-offset, -offset), vec2(0.0f, -offset), vec2( offset, -offset)
   );
   float kernel[9] = float[](
      1.0, 1.0, 1.0,
      1.0, -8.0, 1.0,
      1.0, 1.0, 1.0
   );
   vec4 col = vec4(0.0f);
   for(int i = 0; i < 9; i++)
   {
      col += texture(sceneTexture, uv + offsets[i]) * kernel[i];
   }
   col.a = 1.0f;

   FragColor = diffuse + col;
}