in vec2 uv;
uniform sampler2D tAlbedo;
uniform bool alphaTest;
void main() { if (alphaTest && texture(tAlbedo, uv).a < 0.45) discard; }
