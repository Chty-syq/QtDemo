//
// Created by syq on 24-4-1.
//

#include "OpenGLWidget.hpp"

OpenGLWidget::OpenGLWidget(QWidget *parent) : QOpenGLWidget(parent) {
    this->camera = std::make_shared<ArcballCamera>(QVector3D(0.0f, 0.0f, -70.0f), 1.0f);
}

OpenGLWidget::~OpenGLWidget() {
    makeCurrent();
    meshes.clear();
    doneCurrent();
};

void OpenGLWidget::initializeGL() {
    initializeOpenGLFunctions();
    glEnable(GL_DEPTH_TEST);
    glClearColor(0, 0.5, 0.7, 1);

    program = std::make_shared<QOpenGLShaderProgram>();
    if (!program->addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/graph_vs.glsl"))   qDebug() << "Error loading vertex shader";
    if (!program->addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/graph_fs.glsl")) qDebug() << "Error loading fragment shader";
    if (!program->link()) qDebug() << "Error linking shader";
    if (!program->bind()) qDebug() << "Error binding shader";
    program->release();

    light_pos = { QVector3D(0, 50, 0), QVector3D(0, -50, 0), QVector3D(-50, 0, 0) };
    //auto model_dir = fs::current_path().parent_path() / "resources" / "models" / "Patrick" / "Patrick.obj";
    //meshes.append(std::make_shared<Mesh>(QString::fromStdString(fs::current_path().parent_path() / "resources" / "models" / "lower.stl")));
    //meshes.append(std::make_shared<Mesh>(QString::fromStdString(fs::current_path().parent_path() / "resources" / "models" / "upper.stl")));
}

void OpenGLWidget::resizeGL(int w, int h) {
    screen_width = w;
    screen_height = h;
    this->UpdateProj();
}


void OpenGLWidget::paintGL() {
    for(const auto &mesh : meshes) {
        DrawMesh(mesh);
    }
}

void OpenGLWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        this->camera->SetMouseStart(ConvertToNDC(event->pos()));
        this->mouse_click = true;
    }
}

void OpenGLWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        this->camera->Update();
        this->mouse_click = false;
    }
}

void OpenGLWidget::mouseMoveEvent(QMouseEvent *event) {
    if (mouse_click) {
        camera->SetMouseCur(ConvertToNDC(event->pos()));
        camera->Rotate();
        update();
    }
}

void OpenGLWidget::wheelEvent(QWheelEvent *event) {
    zoom -= (float)event->angleDelta().y() * 0.01f;
    zoom = std::min(std::max(zoom, 1.0f), 160.0f);  //限制范围
    this->UpdateProj();
    this->update();
}

void OpenGLWidget::LoadSubMesh(const std::shared_ptr<SubMesh>& mesh) {
    program->bind();
    mesh->vao.create();
    QOpenGLVertexArrayObject::Binder binder(&mesh->vao);

    mesh->vbo.create();
    mesh->vbo.setUsagePattern(QOpenGLBuffer::StaticDraw);
    mesh->vbo.bind();
    mesh->vbo.allocate(mesh->vertices.constData(), mesh->vertices.size() * sizeof(Vertex));

    mesh->ebo.create();
    mesh->ebo.setUsagePattern(QOpenGLBuffer::StaticDraw);
    mesh->ebo.bind();
    mesh->ebo.allocate(mesh->indices.constData(), mesh->indices.size() * sizeof(GLuint));

    program->setAttributeBuffer(0, GL_FLOAT, 0, 3, sizeof(Vertex));
    program->enableAttributeArray(0);
    program->setAttributeBuffer(1, GL_FLOAT, offsetof(Vertex, tex_coords), 2, sizeof(Vertex));
    program->enableAttributeArray(1);
    program->setAttributeBuffer(2, GL_FLOAT, offsetof(Vertex, normal), 3, sizeof(Vertex));
    program->enableAttributeArray(2);
    mesh->initialized = true;
}

void OpenGLWidget::DrawMesh(const std::shared_ptr<Mesh>& mesh) {
    QMatrix4x4 view;
    view.translate(camera->position);
    view.rotate(camera->pose_cur);
    program->bind();
    program->setUniformValue("projection", projection);
    program->setUniformValue("view", view);
    program->setUniformValue("model", QMatrix4x4());
    program->setUniformValue("fTexture", 0);
//    program->setUniformValue("fLightPos[0]", QVector3D(0, 0, 50));
//    program->setUniformValue("fLightPos[1]", QVector3D(0, 0, -50));
    program->setUniformValue("fLightPos[2]", QVector3D(0, 50, 0));
    program->setUniformValue("fLightPos[1]", QVector3D(0, -50, 0));
    program->setUniformValue("fLightPos[0]", QVector3D(-50, 0, 0));
//    program->setUniformValue("fLightPos[1]", QVector3D(-50, 0, 0));
    program->setUniformValue("fViewPos", camera->position);
    program->setUniformValue("blinn", true);
    program->setUniformValue("material.mAmbient", QVector3D(0.1f, 0.1f, 0.1f));
    program->setUniformValue("material.mDiffuse", QVector3D(1.0f, 1.0f, 1.0f) * 0.5);
    program->setUniformValue("material.mSpecular", QVector3D(1.0f, 1.0f, 1.0f));
    program->setUniformValue("material.mShininess", 24.0f);
    for (const auto &submesh: mesh->sub_meshes) {
        if (!submesh->initialized) {
            this->LoadSubMesh(submesh);
        }
        for (int i = 0; i < submesh->textures.size(); ++i) {
            auto texture = submesh->textures[i];
            if (texture.gl_texture != nullptr && texture.gl_texture->isCreated()) {
                glActiveTexture(GL_TEXTURE0 + i);
                texture.gl_texture->bind();
            }
        }
        QOpenGLVertexArrayObject::Binder binder(&submesh->vao);
        if(submesh->indices.empty())  glDrawArrays(GL_TRIANGLES, 0, submesh->vertices.size());
        else glDrawElements(GL_TRIANGLES, submesh->indices.size(), GL_UNSIGNED_INT, nullptr);
        for (auto & texture : submesh->textures) if(texture.gl_texture != nullptr && texture.gl_texture->isCreated()) {
            texture.gl_texture->release();
        }
    }
    program->release();
}

QVector2D OpenGLWidget::ConvertToNDC(QPoint pos) const {
    int half_w = screen_width >> 1;
    int half_h = screen_height >> 1;
    float x = (float)(pos.x() - half_w) / (float)half_w;
    float y = (float)(half_h - pos.y()) / (float)half_h;
    return {x, y};
}

void OpenGLWidget::UpdateProj() {
    projection.setToIdentity();
    projection.perspective(zoom, GLfloat(screen_width) / GLfloat(screen_height), 0.1f, 100.0f);
}

void OpenGLWidget::SetPoseDefault() {
    camera->pose = camera->pose_cur = QQuaternion();
    update();
}

void OpenGLWidget::AddMesh(const QString &path) {
    auto mesh = std::make_shared<Mesh>(path);
    this->meshes.append(mesh);
}
