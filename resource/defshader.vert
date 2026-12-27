uniform mat3 proj;
uniform mat3 model;

layout(location = 0) in vec2 attrpos;
layout(location = 1) in vec2 attrtexuv;
layout(location = 2) in vec4 attrcolor;

out vec2 texuv;
out vec4 color;

void main() {
  vec3 pos = proj * model * vec3(attrpos, 1.0);
  gl_Position = vec4(pos.xy, 0.0, 1.0);
  texuv = attrtexuv;
  color = attrcolor;
}