
#version 330

in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec4 vertexColor;
in vec3 vertexNormal;

out vec2 fragTexCoord;
out vec4 fragColor;

out vec3 sunPos;
out vec3 sunRot;
out vec3 fragNormal;
out vec3 fragPos;

uniform mat4 mvp;
uniform mat4 matModel;
uniform vec3 sunPosition;
uniform vec3 sunRotation;

void main()
{
    fragTexCoord = vertexTexCoord;
    fragColor = vertexColor;

    sunPos = sunPosition;
    sunRot = sunRotation;

    // Transform position into world space
    vec4 worldPos = matModel * vec4(vertexPosition, 1.0);

    fragPos = worldPos.xyz;

    // Correctly transform normals
    fragNormal = normalize(
        mat3(transpose(inverse(matModel))) * vertexNormal
    );

    gl_Position = mvp * vec4(vertexPosition, 1.0);
}
