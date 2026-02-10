// scene3dmanager.h

#ifndef SCENE3DMANAGER_H
#define SCENE3DMANAGER_H

#include <QObject>
#include <QTimer>
#include <QJsonObject>
#include <QJsonArray>
#include <Qt3DExtras/Qt3DWindow>
#include <Qt3DCore/QEntity>
#include <Qt3DCore/QTransform>
#include <Qt3DRender/QCamera>
#include <Qt3DExtras/QOrbitCameraController>
#include <Qt3DExtras/QPhongMaterial>

class Scene3DManager : public QObject
{
    Q_OBJECT

public:
    explicit Scene3DManager(QWidget* container, QObject* parent = nullptr);
    ~Scene3DManager();

    // 场景管理
    void loadScenarioScene(const QString& scenarioType);
    void resetScene();

    // 仿真状态更新
    void updateSimulationState(const QJsonObject& state);

    // 动画控制
    void startAnimation();
    void stopAnimation();

signals:
    void sceneInitialized();  // 场景初始化完成信号
    void animationFrameUpdated(const QJsonObject& frameData);

private slots:
    void performDelayedInit();  // +++ 修改：延迟初始化槽函数 +++
    void onAnimationFrame();

private:
    // 初始化方法
    void setupBasicScene();
    void setupLighting();

    // 场景设置方法
    void setupClearSkyScene();
    void setupCloudShadowScene();
    void setupMultiCloudScene();
    void setupHazeScene();
    void setupHighTempScene();
    void setupRainScene();
    void setupPollutionScene();
    void setupFaultScene();
    void setupGridEventScene();
    void setupComplexScene();

    // 清理方法
    void cleanup();
    void cleanupDynamicEntities();

private:
    // 容器和视图
    QWidget* m_container;
    Qt3DExtras::Qt3DWindow* m_view;
    Qt3DCore::QEntity* m_rootEntity;
    Qt3DRender::QCamera* m_camera;
    Qt3DExtras::QOrbitCameraController* m_camController;

    // 基础实体
    Qt3DCore::QEntity* m_groundEntity;
    Qt3DCore::QEntity* m_sunEntity;
    Qt3DCore::QEntity* m_pvPanelEntity;
    Qt3DCore::QEntity* m_skyEntity;

    // 场景元素实体
    Qt3DCore::QEntity* m_cloudEntity;
    Qt3DCore::QEntity* m_rainEntity;
    Qt3DCore::QEntity* m_hazeEntity;
    Qt3DCore::QEntity* m_faultIndicator;

    // 变换组件
    Qt3DCore::QTransform* m_groundTransform;
    Qt3DCore::QTransform* m_sunTransform;
    Qt3DCore::QTransform* m_panelTransform;
    Qt3DCore::QTransform* m_cloudTransform;

    // 材质组件
    Qt3DExtras::QPhongMaterial* m_groundMaterial;
    Qt3DExtras::QPhongMaterial* m_sunMaterial;
    Qt3DExtras::QPhongMaterial* m_panelMaterial;
    Qt3DExtras::QPhongMaterial* m_cloudMaterial;

    // 动态实体列表
    QList<Qt3DCore::QEntity*> m_dynamicEntities;

    // 动画
    QTimer* m_animationTimer;

    // 状态
    QString m_currentScenario;
    bool m_initialized;  // 初始化标志
};

#endif // SCENE3DMANAGER_H
