#version 330 core
layout (location = 0) in vec4 vertex;
uniform vec2 screenSize;
out vec2 TexCoords;

void main() {
  vec2 position = vec2(vertex.x / screenSize.x * 2.0 - 1.0,
                       vertex.y / screenSize.y * 2.0 - 1.0);
  gl_Position = vec4(position, 0.0, 1.0);
  TexCoords = vertex.zw;
}
