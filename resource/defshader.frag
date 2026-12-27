uniform sampler2D sampler;

in vec2 texuv;
in vec4 color;

out vec4 fragcolor;

void main() {
  fragcolor = texture(sampler, texuv) * color;
}