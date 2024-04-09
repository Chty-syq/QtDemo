//
// Created by syq on 24-4-2.
//

#pragma once
#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include <QtMath>

class ArcballCamera {
public:
    QVector3D position;
    float radius;
    QQuaternion pose, pose_cur;  //初始位姿和当前位姿
    QVector3D mouse_start;
    QVector3D mouse_cur;
    float zoom = 45.0f;
    float aspect = 1.0f;
    float near = 0.1f;
    float far = 300.0f;

    explicit ArcballCamera(QVector3D position, float radius);
    void Reset();
    void SetMouseStart(QVector2D pos);
    void SetMouseCur(QVector2D pos);
    void Rotate();
    void Update();
    QMatrix4x4 GetProjPerp() const;
    QMatrix4x4 GetProjOrtho() const;
    QMatrix4x4 GetView() const;
};

