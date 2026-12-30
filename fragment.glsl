
#version 330 core

out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec3 LocalPos;
in vec4 FragPosLightSpace;
in vec4 ReflectionClipPos;

uniform vec3 lightDir;
uniform vec3 lightColor;
uniform vec3 ambientColor;
uniform vec3 viewPos;
uniform vec3 objectColor;
uniform vec3 fogColor;

uniform float lightIntensity;
uniform float fogStart;
uniform float fogEnd;
uniform float alpha;
uniform float time;
uniform float pointLightPower;

uniform int isWater;
uniform int useReflection;
uniform int pointLightOn;
uniform int isTerrain;
uniform int isGlass;
uniform int materialPattern;

const int MAX_RESTAURANT_LIGHTS = 8;

uniform int restaurantLightCount;
uniform vec3 restaurantLightPositions[MAX_RESTAURANT_LIGHTS];
uniform vec3 restaurantLightColors[MAX_RESTAURANT_LIGHTS];
uniform float restaurantLightPowers[MAX_RESTAURANT_LIGHTS];

uniform vec3 pointLightPos;
uniform vec3 pointLightColor;

uniform sampler2D shadowMap;
uniform sampler2D reflectionTexture;

// ============================================================
// SHADOW CALCULATION
// ============================================================

float CalculateShadow(vec3 N, vec3 L)
{
    vec3 projectedCoords =
        FragPosLightSpace.xyz / FragPosLightSpace.w;

    projectedCoords = projectedCoords * 0.5 + 0.5;

    if (projectedCoords.z > 1.0 ||
        projectedCoords.z < 0.0)
        return 0.0;

    if (projectedCoords.x < 0.0 ||
        projectedCoords.x > 1.0 ||
        projectedCoords.y < 0.0 ||
        projectedCoords.y > 1.0)
        return 0.0;

    float currentDepth = projectedCoords.z;

    float NdotL = max(dot(N, L), 0.0);

    float bias = max(
        0.0030 * (1.0 - NdotL),
        0.0012
    );

    vec2 texelSize =
        1.0 / vec2(textureSize(shadowMap, 0));

    float shadow = 0.0;

    for (int x = -1; x <= 1; x++)
    {
        for (int y = -1; y <= 1; y++)
        {
            float closestDepth = texture(
                shadowMap,
                projectedCoords.xy +
                vec2(x, y) * texelSize
            ).r;

            shadow +=
                currentDepth - bias > closestDepth
                ? 1.0
                : 0.0;
        }
    }

    return shadow / 9.0;
}

// ============================================================
// MAIN
// ============================================================

void main()
{
    vec3 N = normalize(Normal);
    vec3 L = normalize(-lightDir);
    vec3 V = normalize(viewPos - FragPos);

    float diffuse = max(dot(N, L), 0.0);

    vec3 surfaceColor = objectColor;

    // ========================================================
    // WOOD
    // ========================================================

    if (materialPattern == 1)
    {
        float grain =
            0.90 + 0.10 *
            sin(FragPos.x * 27.0 +
            sin(FragPos.z * 5.0) * 1.8);

        float knots =
            0.96 + 0.04 *
            sin(FragPos.x * 6.0 + FragPos.z * 2.0);

        surfaceColor *= grain * knots;
    }

    // ========================================================
    // STONE
    // ========================================================

    else if (materialPattern == 2)
    {
        vec2 tileCoord = FragPos.xz * 0.62;
        vec2 tileCell = abs(fract(tileCoord) - vec2(0.5));

        float seam =
            1.0 - smoothstep(
                0.455,
                0.485,
                max(tileCell.x, tileCell.y)
            );

        surfaceColor *= mix(0.70, 1.04, seam);
    }

    // ========================================================
    // METAL
    // ========================================================

    else if (materialPattern == 3)
    {
        float brushed =
            0.94 + 0.06 *
            sin(FragPos.y * 95.0 + FragPos.z * 3.5);

        surfaceColor *= brushed;
    }

    // ========================================================
    // BRICK
    // ========================================================

    else if (materialPattern == 4)
    {
        vec2 wallCoord =
            abs(N.z) > 0.5 ? FragPos.xy : FragPos.zy;

        vec2 brickCoord = wallCoord * 0.70;

        brickCoord.x +=
            mod(floor(brickCoord.y), 2.0) * 0.5;

        vec2 brickCell = fract(brickCoord);

        float mortar =
            step(0.045, brickCell.x) *
            step(0.045, brickCell.y);

        mortar *=
            step(brickCell.x, 0.955) *
            step(brickCell.y, 0.955);

        surfaceColor *= mix(0.62, 1.0, mortar);
    }

    // ========================================================
    // BASIC LIGHTING
    // ========================================================

    vec3 ambient = ambientColor * surfaceColor;

    vec3 diffuseLight =
        surfaceColor *
        lightColor *
        diffuse *
        lightIntensity;

    float shadow = 0.0;

    if (isWater == 0)
        shadow = CalculateShadow(N, L);

    vec3 result =
        ambient +
        diffuseLight * (1.0 - shadow);

    // Specular
    vec3 H = normalize(L + V);

    float specular = pow(
        max(dot(N, H), 0.0),
        48.0
    );

    result +=
        lightColor *
        specular *
        0.22 *
        (1.0 - shadow);

    // ========================================================
    // TERRAIN
    // ========================================================

    if (isTerrain == 1)
    {
        float sandPattern =
            sin(FragPos.x * 2.4) *
            cos(FragPos.z * 2.0);

        result *= 0.96 + 0.04 * sandPattern;

        float caustic =
            sin(FragPos.x * 0.55 + time * 0.7) *
            cos(FragPos.z * 0.48 - time * 0.6);

        caustic = max(caustic, 0.0);

        result +=
            vec3(0.10, 0.16, 0.18) *
            caustic * 0.20;
    }

    // ========================================================
    // POINT LIGHT
    // ========================================================

    if (pointLightOn == 1)
    {
        vec3 delta = pointLightPos - FragPos;

        float distanceToLight =
            max(length(delta), 0.001);

        vec3 pointDirection =
            delta / distanceToLight;

        float attenuation =
            1.0 /
            (
                1.0 +
                0.08 * distanceToLight +
                0.025 * distanceToLight * distanceToLight
            );

        float pointDiffuse =
            max(dot(N, pointDirection), 0.0);

        result +=
            pointLightColor *
            pointLightPower *
            attenuation *
            (0.2 + pointDiffuse);
    }

    // ========================================================
    // RESTAURANT LIGHTS
    // ========================================================

    int safeRestaurantLightCount =
        clamp(
            restaurantLightCount,
            0,
            MAX_RESTAURANT_LIGHTS
        );

    for (int i = 0; i < safeRestaurantLightCount; ++i)
    {
        vec3 delta =
            restaurantLightPositions[i] - FragPos;

        float distanceToLight =
            max(length(delta), 0.001);

        vec3 pointDirection =
            delta / distanceToLight;

        float attenuation =
            1.0 /
            (
                1.0 +
                0.08 * distanceToLight +
                0.025 * distanceToLight * distanceToLight
            );

        float pointDiffuse =
            max(dot(N, pointDirection), 0.0);

        result +=
            restaurantLightColors[i] *
            surfaceColor *
            restaurantLightPowers[i] *
            attenuation *
            (0.12 + pointDiffuse);
    }

    // ========================================================
    // GLASS
    // ========================================================

    if (isGlass == 1)
    {
        float glassEdge =
            pow(1.0 - max(dot(N, V), 0.0), 2.0);

        result = mix(
            result,
            vec3(0.23, 0.68, 0.82),
            0.18 + 0.18 * glassEdge
        );

        result +=
            vec3(0.22, 0.42, 0.50) *
            glassEdge * 0.28;
    }

    // ========================================================
    // HARBOR WATER WITH REFLECTION
    // ========================================================

    if (isWater == 1 && useReflection == 1)
    {
        float wavePattern =
            sin(LocalPos.x * 0.34 + time * 0.8) *
            cos(LocalPos.z * 0.28 - time * 0.65);

        float wave = 0.5 + 0.5 * wavePattern;

        vec3 deepWater =
            vec3(0.025, 0.24, 0.38);

        vec3 brightWater =
            vec3(0.12, 0.60, 0.78);

        vec3 waterColor =
            mix(deepWater, brightWater, wave);

        // Reflection coordinates
        vec2 reflectionUV =
            ReflectionClipPos.xy /
            max(ReflectionClipPos.w, 0.0001);

        reflectionUV =
            reflectionUV * 0.5 + 0.5;

        // Water distortion
        vec2 distortion;

        distortion.x =
            sin(LocalPos.x * 0.35 + time) * 0.008;

        distortion.y =
            cos(LocalPos.z * 0.30 + time * 0.8) * 0.008;

        reflectionUV += distortion;

        vec3 reflectionColor = waterColor;

        if (
            reflectionUV.x >= 0.0 &&
            reflectionUV.x <= 1.0 &&
            reflectionUV.y >= 0.0 &&
            reflectionUV.y <= 1.0
        )
        {
            reflectionColor = texture(
                reflectionTexture,
                reflectionUV
            ).rgb;
        }

        // Fresnel
        float fresnel = pow(
            1.0 - max(dot(N, V), 0.0),
            3.0
        );

        float reflectionStrength =
            mix(0.50, 0.90, fresnel);

        result = mix(
            waterColor,
            reflectionColor,
            reflectionStrength
        );

        result +=
            vec3(0.18, 0.32, 0.40) *
            fresnel;

        // Water light patterns
        float lightPattern =
            sin(LocalPos.x * 0.42 + time * 1.2) *
            sin(LocalPos.z * 0.38 - time * 0.9);

        lightPattern = max(lightPattern, 0.0);

        result +=
            vec3(0.12, 0.25, 0.30) *
            lightPattern * 0.25;
    }

    // ========================================================
    // OTHER WATER WITHOUT REFLECTION
    // ========================================================

    else if (isWater == 1)
    {
        float wavePattern =
            sin(LocalPos.x * 0.34 + time * 0.8) *
            cos(LocalPos.z * 0.28 - time * 0.65);

        float wave = 0.5 + 0.5 * wavePattern;

        vec3 deepWater =
            vec3(0.025, 0.24, 0.38);

        vec3 brightWater =
            vec3(0.12, 0.60, 0.78);

        result = mix(
            deepWater,
            brightWater,
            wave
        );

        float lightPattern =
            sin(LocalPos.x * 0.42 + time * 1.2) *
            sin(LocalPos.z * 0.38 - time * 0.9);

        lightPattern = max(lightPattern, 0.0);

        result +=
            vec3(0.12, 0.25, 0.30) *
            lightPattern * 0.25;
    }

    // ========================================================
    // FOG
    // ========================================================

    float distanceFromCamera =
        length(viewPos - FragPos);

    float fogFactor = clamp(
        (distanceFromCamera - fogStart) /
        max(fogEnd - fogStart, 0.001),
        0.0,
        1.0
    );

    fogFactor =
        fogFactor * fogFactor *
        (3.0 - 2.0 * fogFactor);

    result = mix(
        result,
        fogColor,
        fogFactor
    );

    result = max(result, vec3(0.0));

    FragColor = vec4(result, alpha);
}
