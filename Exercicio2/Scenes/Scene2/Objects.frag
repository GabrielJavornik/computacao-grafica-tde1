#version 460 core
in vec3 Normal;
in vec2 TexCoord;
out vec4 FragColor;
uniform vec3 objectColor;
uniform bool useTexture;
uniform sampler2D texture1;
void main()
{
    vec3 color = objectColor;
    if (useTexture) color *= texture(texture1, TexCoord).rgb;
    vec3 normal = normalize(Normal);
    float diffuse = max(dot(normal, normalize(vec3(-0.4, 0.9, 0.6))), 0.0);
    FragColor = vec4(color * (0.5 + 0.5 * diffuse), 1.0);
}
