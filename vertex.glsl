
#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat4 lightSpaceMatrix;
uniform mat4 reflectionViewProjection;

uniform float time;
uniform int isWater;

uniform int useClipPlane;
uniform vec4 clipPlane;

out vec3 FragPos;
out vec3 Normal;
out vec3 LocalPos;
out vec4 FragPosLightSpace;
out vec4 ReflectionClipPos;

void main()
{
    vec3 p = aPos;
    vec3 n = aNormal;

    if (isWater == 1)
    {
        float wave1 = 0.10 * sin(p.x * 0.22 + time * 1.35);
        float wave2 = 0.07 * cos(p.z * 0.19 - time * 1.10);
        float wave3 = 0.035 * sin((p.x + p.z) * 0.12 + time * 0.75);

        p.y += wave1 + wave2 + wave3;

        float dx =
            0.022 * cos(p.x * 0.22 + time * 1.35)
            + 0.0042 * cos((p.x + p.z) * 0.12 + time * 0.75);

        float dz =
            -0.0133 * sin(p.z * 0.19 - time * 1.10)
            + 0.0042 * cos((p.x + p.z) * 0.12 + time * 0.75);

        n = normalize(vec3(-dx, 1.0, -dz));
    }

    vec4 worldPosition = model * vec4(p, 1.0);

    FragPos = worldPosition.xyz;
    LocalPos = p;

    mat3 normalMatrix = mat3(transpose(inverse(model)));
    Normal = normalize(normalMatrix * n);

    FragPosLightSpace = lightSpaceMatrix * worldPosition;

    ReflectionClipPos =
        reflectionViewProjection * worldPosition;

    // Clip geometry below the harbor water surface
    if (useClipPlane == 1)
        gl_ClipDistance[0] = dot(worldPosition, clipPlane);
    else
        gl_ClipDistance[0] = 1.0;

    gl_Position = projection * view * worldPosition;
}
