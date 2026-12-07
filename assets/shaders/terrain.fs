
#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

in vec3 sunPos;
in vec3 sunRot;
in vec3 fragNormal;
in vec3 fragPos;

out vec4 finalColor;

uniform vec3 cameraPos;

void main()
{
    // Normalize surface normal
    vec3 N = normalize(fragNormal);

    // Direction from the terrain towards the sun
    vec3 L = normalize(-sunRot);

    // Direction towards the camera
    vec3 V = normalize(cameraPos - fragPos);

    // Halfway vector for specular lighting
    vec3 H = normalize(L + V);

    // Sun color (slightly warm)
    vec3 sunColor = vec3(1.0, 0.91, 0.75);

    // Ambient lighting
    vec3 ambientColor = vec3(0.12, 0.16, 0.22);
    float ambientStrength = 0.25;

    vec3 ambient = ambientColor * ambientStrength;

    // Diffuse lighting
    float diff = max(dot(N, L), 0.0);

    vec3 diffuse = sunColor * diff * 0.85;

    // Specular lighting
    float specularStrength = 0.25;
    float spec = pow(max(dot(N, H), 0.0), 64.0);

    vec3 specular = sunColor * spec * specularStrength;

    // Final lighting
    vec3 albedo = vec3(0.0, 0.0, 1.0);

    vec3 result = (ambient + diffuse + specular) * albedo;

    // Simple tone mapping
    result = result / (result + vec3(1.0));

    finalColor = vec4(result, 1.0);
}
