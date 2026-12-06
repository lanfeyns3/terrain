#pragma once

#include <raylib.h>
#include <raymath.h>

void UpdateCamera(Camera3D& camera) {
    float delta = GetFrameTime();
    float movementSpeed = 5.0f;
    float mouseSensitivity = 0.003f;

    // Mouse look (only while holding right click)
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        Vector2 mouseDelta = GetMouseDelta();

        Vector3 forward = Vector3Normalize(
            Vector3Subtract(camera.target, camera.position)
        );

        // Calculate yaw and pitch
        float yaw = atan2f(forward.x, forward.z);
        float pitch = asinf(forward.y);

        yaw -= mouseDelta.x * mouseSensitivity;
        pitch -= mouseDelta.y * mouseSensitivity;

        // Prevent camera from flipping
        if (pitch > 1.5f) pitch = 1.5f;
        if (pitch < -1.5f) pitch = -1.5f;

        // Recalculate forward direction
        forward.x = cosf(pitch) * sinf(yaw);
        forward.y = sinf(pitch);
        forward.z = cosf(pitch) * cosf(yaw);

        camera.target = Vector3Add(camera.position, forward);
    }

    // Calculate movement directions
    Vector3 forward = Vector3Normalize(
        Vector3Subtract(camera.target, camera.position)
    );

    Vector3 right = Vector3Normalize(
        Vector3CrossProduct(forward, camera.up)
    );

    Vector3 movement = { 0 };

    if (IsKeyDown(KEY_W))
        movement = Vector3Add(movement, forward);

    if (IsKeyDown(KEY_S))
        movement = Vector3Subtract(movement, forward);

    if (IsKeyDown(KEY_D))
        movement = Vector3Add(movement, right);

    if (IsKeyDown(KEY_A))
        movement = Vector3Subtract(movement, right);

    // Normalize diagonal movement
    if (Vector3Length(movement) > 0.0f)
        movement = Vector3Normalize(movement);

    movement = Vector3Scale(movement, movementSpeed * delta);

    camera.position = Vector3Add(camera.position, movement);
    camera.target = Vector3Add(camera.target, movement);
}