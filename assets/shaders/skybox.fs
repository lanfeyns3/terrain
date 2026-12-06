
#version 330

in vec3 fragPosition;

uniform samplerCube environmentMap;

out vec4 finalColor;

void main()
{
    vec3 direction = normalize(fragPosition);

    vec3 skyColor = texture(environmentMap, direction).rgb;

    finalColor = vec4(skyColor, 1.0);
}
