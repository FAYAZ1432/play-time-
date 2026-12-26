// دوال OpenGL 3.3 التي يحتاجها محرك الرسم ولا توفرها rlgl (الظلال، والخامات ثلاثية الأبعاد، والأهداف المتعددة).
#pragma once
#include <cstddef>

#define GL_FUNCTIONS(X) \
    X(void, GenTextures, (int, unsigned*)) X(void, DeleteTextures, (int, const unsigned*)) \
    X(void, BindTexture, (unsigned, unsigned)) X(void, ActiveTexture, (unsigned)) \
    X(void, TexImage2D, (unsigned, int, int, int, int, int, unsigned, unsigned, const void*)) \
    X(void, TexImage3D, (unsigned, int, int, int, int, int, int, unsigned, unsigned, const void*)) \
    X(void, CompressedTexImage2D, (unsigned, int, unsigned, int, int, int, int, const void*)) \
    X(void, TexSubImage3D, (unsigned, int, int, int, int, int, int, int, unsigned, unsigned, const void*)) \
    X(void, TexParameteri, (unsigned, unsigned, int)) X(void, TexParameterf, (unsigned, unsigned, float)) \
    X(void, GenerateMipmap, (unsigned)) X(void, PixelStorei, (unsigned, int)) \
    X(void, GenFramebuffers, (int, unsigned*)) X(void, DeleteFramebuffers, (int, const unsigned*)) \
    X(void, BindFramebuffer, (unsigned, unsigned)) X(unsigned, CheckFramebufferStatus, (unsigned)) \
    X(void, FramebufferTexture2D, (unsigned, unsigned, unsigned, unsigned, int)) \
    X(void, Finish, ()) X(void, GetQueryObjectuiv, (unsigned, unsigned, unsigned*)) X(void, DrawBuffers, (int, const unsigned*)) X(void, DrawBuffer, (unsigned)) X(void, ReadBuffer, (unsigned)) \
    X(void, BlitFramebuffer, (int, int, int, int, int, int, int, int, unsigned, unsigned)) \
    X(void, ReadPixels, (int, int, int, int, unsigned, unsigned, void*)) \
    X(void, Viewport, (int, int, int, int)) X(void, Scissor, (int, int, int, int)) \
    X(void, Enable, (unsigned)) X(void, Disable, (unsigned)) \
    X(void, DepthFunc, (unsigned)) X(void, DepthMask, (unsigned char)) X(void, CullFace, (unsigned)) \
    X(void, ColorMask, (unsigned char, unsigned char, unsigned char, unsigned char)) \
    X(void, ColorMaski, (unsigned, unsigned char, unsigned char, unsigned char, unsigned char)) \
    X(void, BlendFunc, (unsigned, unsigned)) X(void, BlendEquation, (unsigned)) X(void, PolygonOffset, (float, float)) \
    X(void, Clear, (unsigned)) X(void, ClearColor, (float, float, float, float)) \
    X(void, GenVertexArrays, (int, unsigned*)) X(void, BindVertexArray, (unsigned)) X(void, DeleteVertexArrays, (int, const unsigned*)) \
    X(void, GenBuffers, (int, unsigned*)) X(void, BindBuffer, (unsigned, unsigned)) X(void, DeleteBuffers, (int, const unsigned*)) \
    X(void, BufferData, (unsigned, ptrdiff_t, const void*, unsigned)) \
    X(void, EnableVertexAttribArray, (unsigned)) \
    X(void, VertexAttribPointer, (unsigned, int, unsigned, unsigned char, int, const void*)) \
    X(void, DrawElements, (unsigned, int, unsigned, const void*)) \
    X(void, DrawElementsInstanced, (unsigned, int, unsigned, const void*, int)) \
    X(void, DrawArrays, (unsigned, int, int)) \
    X(unsigned, CreateShader, (unsigned)) X(void, ShaderSource, (unsigned, int, const char* const*, const int*)) \
    X(void, CompileShader, (unsigned)) X(void, GetShaderiv, (unsigned, unsigned, int*)) \
    X(void, GetShaderInfoLog, (unsigned, int, int*, char*)) X(void, DeleteShader, (unsigned)) \
    X(unsigned, CreateProgram, ()) X(void, AttachShader, (unsigned, unsigned)) X(void, LinkProgram, (unsigned)) \
    X(void, GetProgramiv, (unsigned, unsigned, int*)) X(void, GetProgramInfoLog, (unsigned, int, int*, char*)) \
    X(void, DeleteProgram, (unsigned)) X(void, UseProgram, (unsigned)) X(int, GetUniformLocation, (unsigned, const char*)) \
    X(void, Uniform1i, (int, int)) X(void, Uniform1f, (int, float)) X(void, Uniform2f, (int, float, float)) \
    X(void, Uniform1iv, (int, int, const int*)) \
    X(void, Uniform3f, (int, float, float, float)) X(void, Uniform4f, (int, float, float, float, float)) \
    X(void, Uniform4fv, (int, int, const float*)) X(void, UniformMatrix4fv, (int, int, unsigned char, const float*)) \
    X(void, GenQueries, (int, unsigned*)) X(void, BeginQuery, (unsigned, unsigned)) X(void, EndQuery, (unsigned)) \
    X(void, GetQueryObjectui64v, (unsigned, unsigned, unsigned long long*)) \
    X(unsigned, GetError, ())

#define X(ret, name, args) extern ret(*gl##name) args;
GL_FUNCTIONS(X)
#undef X

bool loadGl();  // بعد فتح النافذة

enum : unsigned {
    GL_TRIANGLES = 4, GL_UNSIGNED_BYTE = 0x1401, GL_UNSIGNED_INT = 0x1405, GL_FLOAT = 0x1406, GL_HALF_FLOAT = 0x140B,
    GL_DEPTH_TEST = 0x0B71, GL_CULL_FACE = 0x0B44, GL_BLEND = 0x0BE2, GL_SCISSOR_TEST = 0x0C11, GL_POLYGON_OFFSET_FILL = 0x8037,
    GL_LESS = 0x0201, GL_LEQUAL = 0x0203, GL_FRONT = 0x0404, GL_BACK = 0x0405,
    GL_ZERO = 0, GL_ONE = 1, GL_SRC_ALPHA = 0x0302, GL_ONE_MINUS_SRC_ALPHA = 0x0303,
    GL_COLOR_BUFFER_BIT = 0x4000, GL_DEPTH_BUFFER_BIT = 0x0100,
    GL_TEXTURE_2D = 0x0DE1, GL_TEXTURE_3D = 0x806F, GL_TEXTURE0 = 0x84C0,
    GL_TEXTURE_MAG_FILTER = 0x2800, GL_TEXTURE_MIN_FILTER = 0x2801, GL_TEXTURE_WRAP_S = 0x2802, GL_TEXTURE_WRAP_T = 0x2803,
    GL_TEXTURE_WRAP_R = 0x8072, GL_NEAREST = 0x2600, GL_LINEAR = 0x2601, GL_LINEAR_MIPMAP_LINEAR = 0x2703,
    GL_REPEAT = 0x2901, GL_CLAMP_TO_EDGE = 0x812F, GL_TEXTURE_MAX_ANISOTROPY = 0x84FE,
    GL_TEXTURE_COMPARE_MODE = 0x884C, GL_TEXTURE_COMPARE_FUNC = 0x884D, GL_COMPARE_REF_TO_TEXTURE = 0x884E,
    GL_RED = 0x1903, GL_RGB = 0x1907, GL_RGBA = 0x1908, GL_R8 = 0x8229, GL_RGBA8 = 0x8058, GL_RGB10_A2 = 0x8059,
    GL_RGBA16F = 0x881A, GL_R11F_G11F_B10F = 0x8C3A, GL_R32F = 0x822E,
    GL_DEPTH_COMPONENT = 0x1902, GL_DEPTH_COMPONENT16 = 0x81A5, GL_DEPTH_COMPONENT24 = 0x81A6,
    GL_COMPRESSED_RGBA_DXT5 = 0x83F3, GL_COMPRESSED_RGB_DXT1 = 0x83F0, GL_COMPRESSED_RG_RGTC2 = 0x8DBD, GL_TEXTURE_MAX_LEVEL = 0x813D,
    GL_FRAMEBUFFER = 0x8D40, GL_READ_FRAMEBUFFER = 0x8CA8, GL_DRAW_FRAMEBUFFER = 0x8CA9,
    GL_COLOR_ATTACHMENT0 = 0x8CE0, GL_DEPTH_ATTACHMENT = 0x8D00, GL_FRAMEBUFFER_COMPLETE = 0x8CD5, GL_NONE = 0,
    GL_ARRAY_BUFFER = 0x8892, GL_ELEMENT_ARRAY_BUFFER = 0x8893, GL_STATIC_DRAW = 0x88E4, GL_STREAM_DRAW = 0x88E0,
    GL_FRAGMENT_SHADER = 0x8B30, GL_VERTEX_SHADER = 0x8B31, GL_COMPILE_STATUS = 0x8B81, GL_LINK_STATUS = 0x8B82,
    GL_TIME_ELAPSED = 0x88BF, GL_QUERY_RESULT = 0x8866, GL_QUERY_RESULT_AVAILABLE = 0x8867, GL_UNPACK_ALIGNMENT = 0x0CF5
};
