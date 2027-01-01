#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <cstdint>

#include "Shader.h"
#include "Camera.h"
#include "Terrain.h"
#include "Lighting.h"
#include "House.h"
#include "Water.h"
#include "RestaurantScene.h"
#include "RestaurantAudio.h"
#include "HarborAudio.h"
#include "Coral.h"
#include "WaterPark.h"
#include "ParticleSystem.h"
#include "RocketPlatform.h"
#include "Harbor.h"
#include "HarborWater.h"
#include "Boat.h"
#include "Submarine.h"
#include "Sailboat.h"

// ============================================================
// GLOBAL VARIABLES
// ============================================================

Camera camera(glm::vec3(0.0f, 3.2f, 24.0f));

float lastX = 640.0f;
float lastY = 400.0f;

bool firstMouse = true;
bool orbitMode = false;
bool insidePineapple = false;

const float PLAYER_RADIUS = 0.45f;

const unsigned int SHADOW_WIDTH = 2048;
const unsigned int SHADOW_HEIGHT = 2048;

const unsigned int REFLECTION_WIDTH = 1024;
const unsigned int REFLECTION_HEIGHT = 1024;

const float HARBOR_WATER_HEIGHT = 0.65f;

// ============================================================
// HOUSE COLLISION
// ============================================================

bool isInsideHouseArea(
    float x,
    float z,
    float minX,
    float maxX,
    float minZ,
    float maxZ
)
{
    float closestX =
        (x < minX) ? minX :
        (x > maxX) ? maxX : x;

    float closestZ =
        (z < minZ) ? minZ :
        (z > maxZ) ? maxZ : z;

    float dx = x - closestX;
    float dz = z - closestZ;

    return dx * dx + dz * dz <
        PLAYER_RADIUS * PLAYER_RADIUS;
}

bool collidesWithHouses(float x, float z)
{
    if (isInsideHouseArea(
        x, z,
        -2.05f, 2.05f,
        -1.85f, 1.85f
    ))
        return true;

    if (isInsideHouseArea(
        x, z,
        -12.7f, -7.3f,
        -7.0f, -3.0f
    ))
        return true;

    if (isInsideHouseArea(
        x, z,
        7.5f, 12.5f,
        -7.2f, -1.2f
    ))
        return true;

    return false;
}

// ============================================================
// WATER PARK COLLISION
// ============================================================

bool collidesWithWaterPark(float x, float z)
{
    const float PARK_X = 22.0f;
    const float PARK_Z = -25.0f;

    if (isInsideHouseArea(
        x, z,
        PARK_X - 10.2f, PARK_X - 3.8f,
        PARK_Z - 1.2f, PARK_Z + 1.2f
    ))
        return true;

    if (isInsideHouseArea(
        x, z,
        PARK_X - 0.5f, PARK_X + 9.0f,
        PARK_Z - 1.65f, PARK_Z + 1.65f
    ))
        return true;

    if (isInsideHouseArea(
        x, z,
        PARK_X + 7.75f, PARK_X + 12.25f,
        PARK_Z - 2.4f, PARK_Z + 2.4f
    ))
        return true;

    if (isInsideHouseArea(
        x, z,
        PARK_X + 13.5f, PARK_X + 18.5f,
        PARK_Z - 1.8f, PARK_Z + 1.8f
    ))
        return true;

    return false;
}

// ============================================================
// WORLD OBJECT COLLISION
// ============================================================

bool collidesWithCircle(
    float x,
    float z,
    float centerX,
    float centerZ,
    float obstacleRadius,
    float playerRadius = PLAYER_RADIUS)
{
    const float dx = x - centerX;
    const float dz = z - centerZ;
    const float radius = obstacleRadius + playerRadius;
    return dx * dx + dz * dz < radius * radius;
}

bool collidesWithWorldObjects(
    float x,
    float z,
    float time,
    const glm::vec3* coralPositions,
    int coralCount)
{
    // Water-park rides, supports, pool walls and swing structures.
    if (collidesWithWaterPark(x, z))
        return true;

    // Coral formations: keep a clearance around every branch cluster.
    for (int i = 0; i < coralCount; ++i)
    {
        if (collidesWithCircle(
            x, z,
            coralPositions[i].x,
            coralPositions[i].z,
            2.00f))
            return true;
    }

    // Rocket launch platform and its fixed tower.
    if (isInsideHouseArea(
        x, z,
        -37.85f, -32.15f,
        15.15f, 20.85f))
        return true;

    // Harbor side beams. The central deck remains walkable.
    if (isInsideHouseArea(x, z, -38.25f, -37.72f, -6.15f, 6.15f) ||
        isInsideHouseArea(x, z, -32.28f, -31.75f, -6.15f, 6.15f))
        return true;

    // Harbor support pillars are below the deck and are intentionally not solid to the walking player.
    // Mooring posts above deck level are tested below.

    for (int iz = -1; iz <= 1; ++iz)
    {
        for (int side = -1; side <= 1; side += 2)
        {
            if (collidesWithCircle(
                x, z,
                -35.0f + static_cast<float>(side) * 2.65f,
                static_cast<float>(iz) * 4.5f,
                0.42f))
                return true;
        }
    }

    // Animated boat: match the horizontal sine-wave translation in Boat::Draw.
    const float boatX = -35.0f + std::sin(time * 0.35f) * 3.0f;
    if (isInsideHouseArea(
        x, z,
        boatX - 2.25f, boatX + 2.25f,
        -18.0f, -8.0f))
        return true;

    // Animated sailboat.
    const float sailboatX = -25.0f + std::sin(time * 0.30f) * 1.5f;
    if (isInsideHouseArea(
        x, z,
        sailboatX - 2.75f, sailboatX + 2.75f,
        -14.35f, -11.65f))
        return true;

    // Animated submarine.
    const float submarineX = -35.0f + std::sin(time * 0.25f) * 2.0f;
    if (isInsideHouseArea(
        x, z,
        submarineX - 3.60f, submarineX + 3.60f,
        -24.0f, -20.0f))
        return true;

    return false;
}

// ============================================================
// HARBOR WALKABLE PLATFORM
// ============================================================

float getHarborFloorHeight(
    float x,
    float z,
    float terrainHeight
)
{
    const float HARBOR_X = -35.0f;
    const float HARBOR_Y = 1.0f;
    const float HARBOR_Z = 0.0f;

    const float MIN_X = HARBOR_X - 3.0f;
    const float MAX_X = HARBOR_X + 3.0f;

    const float MIN_Z = HARBOR_Z - 5.96f;
    const float MAX_Z = HARBOR_Z + 5.96f;

    const float DECK_TOP = HARBOR_Y + 0.125f;

    if (x >= MIN_X && x <= MAX_X &&
        z >= MIN_Z && z <= MAX_Z)
    {
        return (terrainHeight > DECK_TOP)
            ? terrainHeight
            : DECK_TOP;
    }

    return terrainHeight;
}

// ============================================================
// MOUSE CALLBACK
// ============================================================

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (firstMouse)
    {
        lastX = (float)xpos;
        lastY = (float)ypos;
        firstMouse = false;
    }

    float xoffset = (float)xpos - lastX;
    float yoffset = lastY - (float)ypos;

    lastX = (float)xpos;
    lastY = (float)ypos;

    if (!orbitMode)
        camera.ProcessMouseMovement(xoffset, yoffset);
}

// ============================================================
// KEY PRESS DETECTION
// ============================================================

bool pressedOnce(GLFWwindow* window, int key, bool& latch)
{
    bool down = glfwGetKey(window, key) == GLFW_PRESS;
    bool result = down && !latch;

    latch = down;

    return result;
}
// ============================================================
// MAIN
// ============================================================

int main()
{
    if (!glfwInit())
    {
        std::cerr << "GLFW initialization failed\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(
        1280,
        800,
        "Underwater World",
        NULL,
        NULL
    );

    if (!window)
    {
        std::cerr << "Window creation failed\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (glewInit() != GLEW_OK)
    {
        std::cerr << "GLEW initialization failed\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_CULL_FACE);

    // ========================================================
    // OBJECTS AND SHADERS
    // ========================================================

    Shader shader("vertex.glsl", "fragment.glsl");

    Shader depthShader(
        "depth_vertex.glsl",
        "depth_fragment.glsl"
    );

    Terrain terrain;

    Harbor harbor(glm::vec3(
        -35.0f,
        1.0f,
        0.0f
    ));

    HarborWater harborWater(
        glm::vec3(-35.0f, HARBOR_WATER_HEIGHT, -13.0f),
        38.0f,
        42.0f
    );

    Boat boat(glm::vec3(
        -35.0f,
        1.0f,
        -13.0f
    ));

    Sailboat sailboat(glm::vec3(
        -25.0f,
        1.0f,
        -13.0f
    ));

    Submarine submarine(glm::vec3(
        -35.0f,
        -0.2f,
        -22.0f
    ));

    RocketPlatform rocketPlatform(glm::vec3(
        -35.0f,
        terrain.GetHeight(-35.0f, 18.0f),
        18.0f
    ));

    Lighting lighting;
    House house;
    Water water;
    Coral coral;
    ParticleSystem particleSystem;

    RestaurantScene restaurant(glm::vec3(
        0.0f,
        terrain.GetHeight(0.5f, 18.0f) + 0.40f,
        18.0f
    ));

    RestaurantAudio restaurantAudio;
    HarborAudio harborAudio;
    WaterPark waterPark;

    // ========================================================
    // RESTAURANT AUDIO
    // ========================================================

    restaurantAudio.Initialize(
        L"assets/audio/restaurant_music.wav",
        L"assets/audio/restaurant_door.wav"
    );

    // ========================================================
    // HARBOR AUDIO
    // ========================================================

    if (harborAudio.Initialize(
        "Sounds/gentle_waves_stereo.wav"
    ))
    {
        harborAudio.PlayWaves();
        std::cout << "Harbor waves audio started successfully.\n";
    }
    else
    {
        std::cerr << "Failed to initialize harbor waves audio.\n";
    }

    // ========================================================
    // SHADOW FRAMEBUFFER
    // ========================================================

    GLuint shadowFBO = 0;
    GLuint shadowTexture = 0;

    glGenFramebuffers(1, &shadowFBO);
    glGenTextures(1, &shadowTexture);

    glBindTexture(GL_TEXTURE_2D, shadowTexture);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_DEPTH_COMPONENT24,
        SHADOW_WIDTH,
        SHADOW_HEIGHT,
        0,
        GL_DEPTH_COMPONENT,
        GL_FLOAT,
        nullptr
    );

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };

    glTexParameterfv(
        GL_TEXTURE_2D,
        GL_TEXTURE_BORDER_COLOR,
        borderColor
    );

    glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);

    glFramebufferTexture2D(
        GL_FRAMEBUFFER,
        GL_DEPTH_ATTACHMENT,
        GL_TEXTURE_2D,
        shadowTexture,
        0
    );

    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) !=
        GL_FRAMEBUFFER_COMPLETE)
    {
        std::cerr << "Shadow framebuffer is not complete!\n";

        glDeleteTextures(1, &shadowTexture);
        glDeleteFramebuffers(1, &shadowFBO);

        harborAudio.Shutdown();
        restaurantAudio.Shutdown();

        restaurant.Shutdown();
        waterPark.Shutdown();
        coral.Shutdown();
        particleSystem.Shutdown();

        glfwDestroyWindow(window);
        glfwTerminate();

        return -1;
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // ========================================================
    // REFLECTION FRAMEBUFFER
    // ========================================================

    GLuint reflectionFBO = 0;
    GLuint reflectionTexture = 0;
    GLuint reflectionDepthBuffer = 0;

    glGenFramebuffers(1, &reflectionFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, reflectionFBO);

    glGenTextures(1, &reflectionTexture);
    glBindTexture(GL_TEXTURE_2D, reflectionTexture);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGB,
        REFLECTION_WIDTH,
        REFLECTION_HEIGHT,
        0,
        GL_RGB,
        GL_UNSIGNED_BYTE,
        nullptr
    );

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glFramebufferTexture2D(
        GL_FRAMEBUFFER,
        GL_COLOR_ATTACHMENT0,
        GL_TEXTURE_2D,
        reflectionTexture,
        0
    );

    glGenRenderbuffers(1, &reflectionDepthBuffer);

    glBindRenderbuffer(
        GL_RENDERBUFFER,
        reflectionDepthBuffer
    );

    glRenderbufferStorage(
        GL_RENDERBUFFER,
        GL_DEPTH_COMPONENT24,
        REFLECTION_WIDTH,
        REFLECTION_HEIGHT
    );

    glFramebufferRenderbuffer(
        GL_FRAMEBUFFER,
        GL_DEPTH_ATTACHMENT,
        GL_RENDERBUFFER,
        reflectionDepthBuffer
    );

    GLenum reflectionDrawBuffers[] = {
        GL_COLOR_ATTACHMENT0
    };

    glDrawBuffers(1, reflectionDrawBuffers);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) !=
        GL_FRAMEBUFFER_COMPLETE)
    {
        std::cerr << "Reflection framebuffer is not complete!\n";

        glDeleteRenderbuffers(1, &reflectionDepthBuffer);
        glDeleteTextures(1, &reflectionTexture);
        glDeleteFramebuffers(1, &reflectionFBO);

        glDeleteTextures(1, &shadowTexture);
        glDeleteFramebuffers(1, &shadowFBO);

        harborAudio.Shutdown();
        restaurantAudio.Shutdown();

        restaurant.Shutdown();
        waterPark.Shutdown();
        coral.Shutdown();
        particleSystem.Shutdown();

        glfwDestroyWindow(window);
        glfwTerminate();

        return -1;
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    shader.use();
    shader.setInt("shadowMap", 1);
    shader.setInt("reflectionTexture", 2);

    // ========================================================
    // CAMERA
    // ========================================================

    const float initialFloorHeight =
        restaurant.GetPlayerFloorHeight(
            0.0f,
            24.0f,
            terrain.GetHeight(0.0f, 24.0f)
        );

    camera.SetPose(
        glm::vec3(
            0.0f,
            initialFloorHeight + 1.70f,
            24.0f
        ),
        -90.0f,
        -5.0f
    );

    // ========================================================
    // CORAL LOCATIONS
    // ========================================================

    glm::vec3 coralPositions[] =
    {
        glm::vec3(-20.0f, terrain.GetHeight(-20.0f, -18.0f), -18.0f),
        glm::vec3(20.0f, terrain.GetHeight(20.0f, -20.0f), -20.0f),

        glm::vec3(-27.0f, terrain.GetHeight(-27.0f, 10.0f), 10.0f),
        glm::vec3(27.0f, terrain.GetHeight(27.0f, 12.0f), 12.0f),

        glm::vec3(-18.0f, terrain.GetHeight(-18.0f, 32.0f), 32.0f),
        glm::vec3(20.0f, terrain.GetHeight(20.0f, 34.0f), 34.0f),

        glm::vec3(-35.0f, terrain.GetHeight(-35.0f, -32.0f), -32.0f),
        glm::vec3(35.0f, terrain.GetHeight(35.0f, -32.0f), -32.0f)
    };

    const int coralCount =
        sizeof(coralPositions) / sizeof(coralPositions[0]);

    float lastFrame = 0.0f;

    bool fLatch = false;
    bool oLatch = false;
    bool eLatch = false;
    bool lLatch = false;
    bool restaurantDoorLatch = false;
    bool restaurantFanLatch = false;
    bool restaurantMusicLatch = false;
    bool restaurantMusicZoneWasActive = false;

    // ========================================================
    // GAME LOOP
    // ========================================================

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = (float)glfwGetTime();

        float deltaTime = currentFrame - lastFrame;
        deltaTime = (deltaTime > 0.05f) ? 0.05f : deltaTime;

        lastFrame = currentFrame;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        // ====================================================
        // MOVEMENT WITH COLLISION
        // ====================================================

        if (!orbitMode)
        {
            glm::vec3 oldPosition = camera.Position;

            if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
                camera.ProcessKeyboard('W', deltaTime);

            if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
                camera.ProcessKeyboard('S', deltaTime);

            if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
                camera.ProcessKeyboard('A', deltaTime);

            if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
                camera.ProcessKeyboard('D', deltaTime);

            if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
                camera.ProcessKeyboard(' ', deltaTime);

            if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS)
                camera.ProcessKeyboard('C', deltaTime);

            if (!insidePineapple)
            {
                glm::vec3 newPosition = camera.Position;

                camera.Position.x = newPosition.x;
                camera.Position.z = oldPosition.z;

                if (collidesWithHouses(
                    camera.Position.x,
                    camera.Position.z
                ) ||
                    restaurant.CollidesWithPlayer(
                        camera.Position,
                        PLAYER_RADIUS
                    ) ||
                    collidesWithWorldObjects(
                        camera.Position.x,
                        camera.Position.z,
                        currentFrame,
                        coralPositions,
                        coralCount
                    ))
                {
                    camera.Position.x = oldPosition.x;
                }

                camera.Position.z = newPosition.z;

                if (collidesWithHouses(
                    camera.Position.x,
                    camera.Position.z
                ) ||
                    restaurant.CollidesWithPlayer(
                        camera.Position,
                        PLAYER_RADIUS
                    ) ||
                    collidesWithWorldObjects(
                        camera.Position.x,
                        camera.Position.z,
                        currentFrame,
                        coralPositions,
                        coralCount
                    ))
                {
                    camera.Position.z = oldPosition.z;
                }
            }
        }
        // ====================================================
// ORBIT CAMERA
// ====================================================

        if (pressedOnce(window, GLFW_KEY_O, oLatch) &&
            !insidePineapple)
        {
            orbitMode = !orbitMode;
        }

        // ====================================================
        // ENTER / EXIT PINEAPPLE
        // ====================================================

        if (pressedOnce(window, GLFW_KEY_F, fLatch))
        {
            if (!insidePineapple)
            {
                glm::vec2 toDoor(
                    camera.Position.x,
                    camera.Position.z - 3.0f
                );

                if (glm::length(toDoor) < 4.6f &&
                    camera.Position.y < 7.0f)
                {
                    insidePineapple = true;
                    orbitMode = false;

                    house.doorOpen = true;

                    camera.SetPose(
                        glm::vec3(0.0f, 1.85f, 0.45f),
                        90.0f,
                        0.0f
                    );
                }
            }
            else
            {
                insidePineapple = false;
                house.doorOpen = false;

                camera.SetPose(
                    glm::vec3(0.0f, 1.85f, 5.4f),
                    -90.0f,
                    0.0f
                );
            }
        }

        // ====================================================
        // DOOR
        // ====================================================

        if (pressedOnce(window, GLFW_KEY_E, eLatch))
            house.doorOpen = !house.doorOpen;

        // ====================================================
        // INTERIOR LAMP
        // ====================================================

        if (pressedOnce(window, GLFW_KEY_L, lLatch))
            house.lampOn = !house.lampOn;

        // ====================================================
        // RESTAURANT INTERACTION
        // ====================================================

        if (pressedOnce(window, GLFW_KEY_G, restaurantDoorLatch) &&
            restaurant.IsNearDoor(camera.Position, 4.0f))
        {
            restaurant.ToggleDoor();
            restaurantAudio.PlayDoor();
        }

        if (pressedOnce(window, GLFW_KEY_V, restaurantFanLatch) &&
            restaurant.IsNearDoor(camera.Position, 8.0f))
        {
            restaurant.ToggleFan();
        }

        if (pressedOnce(window, GLFW_KEY_M, restaurantMusicLatch) &&
            restaurant.IsInSoundZone(camera.Position, 22.0f))
        {
            restaurantAudio.ToggleBackground();
        }

        const bool insideRestaurantSoundZone =
            restaurant.IsInSoundZone(camera.Position, 22.0f);

        if (insideRestaurantSoundZone &&
            !restaurantMusicZoneWasActive &&
            !restaurantAudio.IsBackgroundEnabled())
        {
            restaurantAudio.PlayBackground();
        }
        else if (!insideRestaurantSoundZone &&
            restaurantMusicZoneWasActive)
        {
            restaurantAudio.StopBackground();
        }

        restaurantMusicZoneWasActive =
            insideRestaurantSoundZone;

        // ====================================================
        // PINEAPPLE INTERIOR COLLISION
        // ====================================================

        if (insidePineapple)
        {
            camera.Position.x =
                (camera.Position.x < -1.48f) ? -1.48f :
                (camera.Position.x > 1.48f) ? 1.48f :
                camera.Position.x;

            if (camera.Position.z < -1.35f)
                camera.Position.z = -1.35f;

            const float DOORWAY_HALF_WIDTH = 0.22f;
            const float FRONT_WALL_LIMIT = 1.25f;
            const float EXIT_LIMIT = 1.90f;

            bool insideDoorway =
                std::abs(camera.Position.x) <=
                DOORWAY_HALF_WIDTH;

            if (camera.Position.z > FRONT_WALL_LIMIT)
            {
                if (!house.doorOpen)
                {
                    camera.Position.z = FRONT_WALL_LIMIT;
                }
                else
                {
                    if (!insideDoorway)
                    {
                        camera.Position.z = FRONT_WALL_LIMIT;
                    }
                    else if (camera.Position.z > EXIT_LIMIT)
                    {
                        float exitX = camera.Position.x;
                        float exitZ = 2.50f;

                        insidePineapple = false;
                        house.doorOpen = false;

                        camera.Position.x = exitX;
                        camera.Position.z = exitZ;

                        camera.Position.y =
                            terrain.GetHeight(exitX, exitZ) + 1.7f;
                    }
                }
            }

            camera.Position.y =
                (camera.Position.y < 1.85f) ? 1.85f :
                (camera.Position.y > 4.15f) ? 4.15f :
                camera.Position.y;

            camera.Position.x =
                (camera.Position.x < -1.48f) ? -1.48f :
                (camera.Position.x > 1.48f) ? 1.48f :
                camera.Position.x;
        }
        else
        {
            camera.Position.x =
                (camera.Position.x < -48.0f) ? -48.0f :
                (camera.Position.x > 48.0f) ? 48.0f :
                camera.Position.x;

            camera.Position.z =
                (camera.Position.z < -48.0f) ? -48.0f :
                (camera.Position.z > 48.0f) ? 48.0f :
                camera.Position.z;

            float groundHeight =
                restaurant.GetPlayerFloorHeight(
                    camera.Position.x,
                    camera.Position.z,
                    terrain.GetHeight(
                        camera.Position.x,
                        camera.Position.z
                    )
                );

            groundHeight = getHarborFloorHeight(
                camera.Position.x,
                camera.Position.z,
                groundHeight
            );

            float minimumHeight = groundHeight + 1.7f;

            if (camera.Position.y < minimumHeight)
                camera.Position.y = minimumHeight;

            if (camera.Position.y > 14.0f)
                camera.Position.y = 14.0f;
        }

        // ====================================================
        // UPDATE OBJECTS
        // ====================================================

        house.Update(deltaTime);
        restaurant.Update(deltaTime);

        // ====================================================
        // HOUSE POSITIONS
        // ====================================================

        glm::vec3 pineapplePosition(
            0.0f,
            terrain.GetHeight(0.0f, 0.0f),
            0.0f
        );

        glm::vec3 rockPosition(
            -10.0f,
            terrain.GetHeight(-10.0f, -5.0f),
            -5.0f
        );

        glm::vec3 woodenPosition(
            10.0f,
            terrain.GetHeight(10.0f, -5.0f),
            -5.0f
        );

        // ====================================================
        // LIGHT SPACE MATRIX
        // ====================================================

        glm::vec3 lightDirection =
            glm::normalize(lighting.sun.direction);

        glm::vec3 lightPosition =
            -lightDirection * 80.0f;

        glm::mat4 lightProjection = glm::ortho(
            -65.0f, 65.0f,
            -65.0f, 65.0f,
            1.0f, 180.0f
        );

        glm::mat4 lightView = glm::lookAt(
            lightPosition,
            glm::vec3(0.0f, 0.0f, 0.0f),
            glm::vec3(0.0f, 1.0f, 0.0f)
        );

        glm::mat4 lightSpaceMatrix =
            lightProjection * lightView;

        // ====================================================
        // SHADOW PASS
        // ====================================================

        glViewport(
            0,
            0,
            SHADOW_WIDTH,
            SHADOW_HEIGHT
        );

        glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);

        glEnable(GL_POLYGON_OFFSET_FILL);
        glPolygonOffset(2.0f, 4.0f);

        glClear(GL_DEPTH_BUFFER_BIT);

        depthShader.use();

        depthShader.setMat4(
            "lightSpaceMatrix",
            lightSpaceMatrix
        );

        terrain.Draw(depthShader);

        house.DrawPineappleHouse(
            depthShader,
            pineapplePosition
        );

        house.DrawRockHouse(
            depthShader,
            rockPosition
        );

        house.DrawHillHouse(
            depthShader,
            woodenPosition
        );

        restaurant.DrawShadow(depthShader);

        glDisable(GL_POLYGON_OFFSET_FILL);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // ====================================================
        // SCREEN SIZE
        // ====================================================

        int width, height;

        glfwGetFramebufferSize(
            window,
            &width,
            &height
        );

        if (height < 1)
            height = 1;

        // ====================================================
        // PROJECTION
        // ====================================================

        glm::mat4 projection = glm::perspective(
            glm::radians(camera.Zoom),
            static_cast<float>(width) /
            static_cast<float>(height),
            0.1f,
            250.0f
        );

        // ====================================================
        // MAIN CAMERA VIEW
        // ====================================================

        glm::vec3 activeViewPos = camera.Position;
        glm::mat4 mainView;

        if (orbitMode)
        {
            float radius = 27.0f;
            float angle = currentFrame * 0.22f;

            activeViewPos = glm::vec3(
                cos(angle) * radius,
                10.0f,
                sin(angle) * radius
            );

            mainView = glm::lookAt(
                activeViewPos,
                glm::vec3(0.0f, 2.0f, 0.0f),
                glm::vec3(0.0f, 1.0f, 0.0f)
            );
        }
        else
        {
            mainView = camera.GetViewMatrix();
        }

        // ====================================================
        // REFLECTION CAMERA
        // ====================================================

        glm::mat4 inverseMainView =
            glm::inverse(mainView);

        glm::vec3 originalCameraPosition =
            glm::vec3(inverseMainView[3]);

        glm::vec3 originalCameraForward =
            -glm::vec3(inverseMainView[2]);

        glm::vec3 originalCameraUp =
            glm::vec3(inverseMainView[1]);

        glm::vec3 reflectedCameraPosition =
            originalCameraPosition;

        reflectedCameraPosition.y =
            2.0f * HARBOR_WATER_HEIGHT -
            originalCameraPosition.y;

        glm::vec3 reflectedCameraForward =
            originalCameraForward;

        reflectedCameraForward.y *= -1.0f;

        glm::vec3 reflectedCameraUp =
            originalCameraUp;

        reflectedCameraUp.y *= -1.0f;

        glm::mat4 reflectionView = glm::lookAt(
            reflectedCameraPosition,
            reflectedCameraPosition + reflectedCameraForward,
            reflectedCameraUp
        );

        glm::mat4 reflectionViewProjection =
            projection * reflectionView;

        // ====================================================
        // MAIN SHADER AND LIGHTING
        // ====================================================

        shader.use();

        shader.setMat4("projection", projection);
        shader.setMat4("lightSpaceMatrix", lightSpaceMatrix);

        shader.setVec3("viewPos", activeViewPos);
        shader.setVec3("lightDir", lighting.sun.direction);
        shader.setVec3("lightColor", lighting.sun.color);

        shader.setFloat(
            "lightIntensity",
            lighting.sun.intensity
        );

        shader.setVec3(
            "ambientColor",
            lighting.ambient.color *
            lighting.ambient.intensity
        );

        shader.setVec3(
            "fogColor",
            glm::vec3(0.025f, 0.20f, 0.29f)
        );

        shader.setFloat("fogStart", 30.0f);
        shader.setFloat("fogEnd", 125.0f);
        shader.setFloat("time", currentFrame);

        shader.setInt("isWater", 0);
        shader.setInt("isTerrain", 1);

        shader.setInt(
            "pointLightOn",
            insidePineapple && house.lampOn ? 1 : 0
        );

        shader.setVec3(
            "pointLightPos",
            glm::vec3(0.0f, 4.15f, -0.25f)
        );

        shader.setVec3(
            "pointLightColor",
            glm::vec3(1.0f, 0.78f, 0.42f)
        );

        shader.setFloat("pointLightPower", 5.0f);

        restaurant.UploadLights(shader);

        shader.setFloat("alpha", 1.0f);

        shader.setInt("shadowMap", 1);
        shader.setInt("reflectionTexture", 2);

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, shadowTexture);

        // ====================================================
        // REFLECTION VIEW PROJECTION
        // ====================================================

        shader.setMat4(
            "reflectionViewProjection",
            reflectionViewProjection
        );
        // ====================================================
// REFLECTION PASS
// Only harbor, boat and sailboat are reflected.
// ====================================================

        glBindFramebuffer(
            GL_FRAMEBUFFER,
            reflectionFBO
        );

        glViewport(
            0,
            0,
            REFLECTION_WIDTH,
            REFLECTION_HEIGHT
        );

        glClearColor(
            0.025f,
            0.20f,
            0.29f,
            1.0f
        );

        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT
        );

        shader.use();

        shader.setMat4("projection", projection);
        shader.setMat4("view", reflectionView);

        shader.setMat4(
            "reflectionViewProjection",
            reflectionViewProjection
        );

        shader.setVec3(
            "viewPos",
            reflectedCameraPosition
        );

        shader.setMat4(
            "lightSpaceMatrix",
            lightSpaceMatrix
        );

        shader.setFloat("time", currentFrame);
        shader.setInt("isWater", 0);
        shader.setInt("isTerrain", 0);
        shader.setFloat("alpha", 1.0f);

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, shadowTexture);

        // Reflect harbor only
        harbor.Draw(shader);

        // Reflect boat
        boat.Draw(
            shader,
            currentFrame
        );

        // Reflect sailboat
        sailboat.Draw(
            shader,
            currentFrame
        );

        // ====================================================
        // END REFLECTION PASS
        // ====================================================

        glBindFramebuffer(
            GL_FRAMEBUFFER,
            0
        );

        // ====================================================
        // MAIN SCREEN PASS
        // ====================================================

        glViewport(
            0,
            0,
            width,
            height
        );

        glClearColor(
            0.025f,
            0.20f,
            0.29f,
            1.0f
        );

        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT
        );

        shader.use();

        shader.setMat4("projection", projection);
        shader.setMat4("view", mainView);

        shader.setMat4(
            "reflectionViewProjection",
            reflectionViewProjection
        );

        shader.setVec3("viewPos", activeViewPos);

        shader.setMat4(
            "lightSpaceMatrix",
            lightSpaceMatrix
        );

        shader.setFloat("time", currentFrame);

        shader.setInt("isWater", 0);
        shader.setInt("isTerrain", 1);

        shader.setInt("shadowMap", 1);
        shader.setInt("reflectionTexture", 2);

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, shadowTexture);

        // ====================================================
        // TERRAIN
        // ====================================================

        terrain.Draw(shader);

        // ====================================================
        // HARBOR WATER WITH REFLECTION
        // ====================================================

        shader.setInt("isTerrain", 0);

        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, reflectionTexture);

        shader.setInt("reflectionTexture", 2);

        harborWater.Draw(
            shader,
            currentFrame,
            reflectionTexture
        );

        // ====================================================
        // HARBOR AND VEHICLES
        // ====================================================

        harbor.Draw(shader);

        boat.Draw(
            shader,
            currentFrame
        );

        sailboat.Draw(
            shader,
            currentFrame
        );

        submarine.Draw(
            shader,
            currentFrame
        );

        rocketPlatform.Draw(
            shader,
            currentFrame
        );

        // ====================================================
        // WATER PARK
        // ====================================================

        waterPark.Draw(
            shader,
            glm::vec3(
                22.0f,
                terrain.GetHeight(22.0f, -25.0f),
                -25.0f
            ),
            currentFrame
        );

        shader.setInt("isTerrain", 0);

        // ====================================================
        // CORAL AND SEAWEED
        // ====================================================

        for (int i = 0; i < coralCount; i++)
        {
            coral.Draw(
                shader,
                coralPositions[i],
                1.0f,
                currentFrame
            );
        }

        // ====================================================
        // HOUSES
        // ====================================================

        house.DrawPineappleHouse(
            shader,
            pineapplePosition
        );

        house.DrawRockHouse(
            shader,
            rockPosition
        );

        house.DrawHillHouse(
            shader,
            woodenPosition
        );

        restaurant.DrawOpaque(shader);

        // ====================================================
        // MAIN WATER
        // ====================================================

        shader.setInt("isWater", 1);
        shader.setFloat("alpha", 0.28f);

        glDepthMask(GL_FALSE);

        water.Draw(
            shader,
            currentFrame
        );

        glDepthMask(GL_TRUE);

        shader.setInt("isWater", 0);
        shader.setFloat("alpha", 1.0f);

        // ====================================================
        // MOVING WATER PARTICLES
        // ====================================================

        particleSystem.Draw(
            shader,
            currentFrame
        );

        restaurant.DrawTransparent(
            shader,
            activeViewPos
        );

        // ====================================================
        // WINDOW TITLE
        // ====================================================

        if (insidePineapple)
        {
            glfwSetWindowTitle(
                window,
                "Pineapple House | WASD - Mouse - F Exit - E Door - L Lamp"
            );
        }
        else
        {
            glfwSetWindowTitle(
                window,
                "Underwater World | WASD - Mouse - O - ESC | Restaurant: G Door, V Fan, M Music"
            );
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // ========================================================
    // CLEANUP
    // ========================================================

    harborAudio.Shutdown();
    restaurantAudio.Shutdown();

    restaurant.Shutdown();
    coral.Shutdown();
    waterPark.Shutdown();
    particleSystem.Shutdown();

    rocketPlatform.Shutdown();
    harbor.Shutdown();
    harborWater.Shutdown();
    boat.Shutdown();
    sailboat.Shutdown();
    submarine.Shutdown();

    // Reflection resources
    glDeleteRenderbuffers(
        1,
        &reflectionDepthBuffer
    );

    glDeleteTextures(
        1,
        &reflectionTexture
    );

    glDeleteFramebuffers(
        1,
        &reflectionFBO
    );

    // Shadow resources
    glDeleteTextures(
        1,
        &shadowTexture
    );

    glDeleteFramebuffers(
        1,
        &shadowFBO
    );

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
    