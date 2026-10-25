#include "CustomCamera.h"
#include "raylib.h"
#include "raymath.h"
#include "rcamera.h"

#define CAMERA_MOVE_SPEED                           5.4f       // Units per second
#define CAMERA_ROTATION_SPEED                       1.5f
#define CAMERA_PAN_SPEED                            2.0f
#define CAMERA_ORBITAL_SPEED                        0.5f       // Radians per second
#define CAMERA_MOUSE_MOVE_SENSITIVITY               0.003f

void UpdateCustomOrbitalCamera(Camera3D *cam) {
    float yawInput = 0.0f;
    float pitchInput = 0.0f;

    // moveInWorldPlane defines if the camera should move relative to the world
    bool moveInWorldPlane = false;

    float cameraMoveSpeed = CAMERA_MOVE_SPEED*GetFrameTime();
    float cameraRotationSpeed = CAMERA_ROTATION_SPEED*GetFrameTime();
    float cameraPanSpeed = CAMERA_PAN_SPEED*GetFrameTime();
    float cameraOrbitalSpeed = CAMERA_ORBITAL_SPEED * GetFrameTime();

    // Keyboard inputs
    if (IsKeyDown(KEY_LEFT))  yawInput -= cameraRotationSpeed;
    if (IsKeyDown(KEY_RIGHT)) yawInput += cameraRotationSpeed;
    if (IsKeyDown(KEY_UP))    pitchInput += cameraRotationSpeed;
    if (IsKeyDown(KEY_DOWN))  pitchInput -= cameraRotationSpeed;
    if (IsKeyDown(KEY_Q)) CameraRoll(cam, -cameraRotationSpeed);
    if (IsKeyDown(KEY_E)) CameraRoll(cam, cameraRotationSpeed);

    if (IsKeyDown(KEY_W)) CameraMoveForward(cam, cameraMoveSpeed, moveInWorldPlane);
    if (IsKeyDown(KEY_A)) CameraMoveRight(cam, -cameraMoveSpeed, moveInWorldPlane);
    if (IsKeyDown(KEY_S)) CameraMoveForward(cam, -cameraMoveSpeed, moveInWorldPlane);
    if (IsKeyDown(KEY_D)) CameraMoveRight(cam, cameraMoveSpeed, moveInWorldPlane);
    if (IsKeyDown(KEY_R)) CameraMoveUp(cam, cameraMoveSpeed);
    if (IsKeyDown(KEY_F)) CameraMoveUp(cam, -cameraMoveSpeed);

    // Mouse input accumulation
    Vector2 mouseDelta = GetMouseDelta();
    yawInput   -= mouseDelta.x * CAMERA_MOUSE_MOVE_SENSITIVITY;
    pitchInput += mouseDelta.y * CAMERA_MOUSE_MOVE_SENSITIVITY;

    // Direction vector points from target to camera (since it loops around a sphere)
    Vector3 dir = Vector3Subtract(cam->position, cam->target);
    float radius = Vector3Length(dir);
    dir = Vector3Normalize(dir);

    // Compute the exact local Right vector from current direction and local Up
    Vector3 right = Vector3Normalize(Vector3CrossProduct(dir, cam->up));
    cam->up = Vector3Normalize(Vector3CrossProduct(right, dir));

    // Pitch happens around the local Right vector
    Quaternion pitchRot = QuaternionFromAxisAngle(right, pitchInput);
    // Yaw happens around the local Up vector
    Quaternion yawRot = QuaternionFromAxisAngle(cam->up, yawInput);

    // Combine rotations (Order matters in space orientation!)
    Quaternion totalRot = QuaternionMultiply(pitchRot, yawRot);

     // Transform the look-direction vector
    dir = Vector3RotateByQuaternion(dir, totalRot);

    // Transform the Up vector so it smoothly loops upside down with the camera
    cam->up = Vector3RotateByQuaternion(cam->up, totalRot);

     // Update Camera Position relative to target
    cam->position = Vector3Add(cam->target, Vector3Scale(dir, radius));
}
