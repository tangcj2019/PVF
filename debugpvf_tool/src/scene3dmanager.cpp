// scene3dmanager.cpp
#include "scene3dmanager.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QSettings>
#include <QUuid>
#include <QDateTime>
#include <QScrollBar>
#include <QHeaderView>
#include <QtCharts/QDateTimeAxis>
#include <QDir>
#include <QFileInfo>
#include <QtMath>
#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QElapsedTimer>
#include <QDialog>
#include <QSplitter>
#include <QComboBox>
#include <QDateTimeEdit>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QFrame>
#include <QTableWidget>
#include <QProgressBar>
#include <QCheckBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QScrollArea>
#include <QMap>
#include <QVector>
#include <QTimer>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <memory>
#include <QThread>
#include <Qt3DRender/QRenderSettings>
#include <Qt3DExtras/QForwardRenderer>



#include <QDebug>
#include <QVBoxLayout>
#include <Qt3DExtras/QCuboidMesh>
#include <Qt3DExtras/QSphereMesh>
#include <Qt3DExtras/QPhongMaterial>
#include <Qt3DRender/QDirectionalLight>
#include <Qt3DRender/QPointLight>
#include <QQuaternion>
#include <QtMath>

// ============================================
// 构造函数和析构函数
// ============================================
// scene3dmanager.cpp

Scene3DManager::Scene3DManager(QWidget* container, QObject* parent)
    : QObject(parent)
    , m_container(container)
    , m_view(nullptr)
    , m_rootEntity(nullptr)
    , m_camera(nullptr)
    , m_camController(nullptr)
    , m_groundEntity(nullptr)
    , m_sunEntity(nullptr)
    , m_pvPanelEntity(nullptr)
    , m_skyEntity(nullptr)
    , m_cloudEntity(nullptr)
    , m_rainEntity(nullptr)
    , m_hazeEntity(nullptr)
    , m_faultIndicator(nullptr)
    , m_groundTransform(nullptr)
    , m_sunTransform(nullptr)
    , m_panelTransform(nullptr)
    , m_cloudTransform(nullptr)
    , m_groundMaterial(nullptr)
    , m_sunMaterial(nullptr)
    , m_panelMaterial(nullptr)
    , m_cloudMaterial(nullptr)
    , m_animationTimer(nullptr)
    , m_initialized(false)
{
    qDebug() << "[3D] Scene3DManager::Scene3DManager() 开始";

    /* 1. 设置表面格式（在创建窗口前设置） */
    QSurfaceFormat format;
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    format.setSamples(4);
    format.setSwapBehavior(QSurfaceFormat::DoubleBuffer);

    /* 2. 创建Qt3D窗口 */
    m_view = new Qt3DExtras::Qt3DWindow();
    m_view->setFormat(format);

    QWidget* widget = QWidget::createWindowContainer(m_view, container);
    widget->setMinimumSize(200, 200);

    if (!container->layout()) {
        auto* lay = new QVBoxLayout(container);
        lay->setContentsMargins(0, 0, 0, 0);
        lay->addWidget(widget);
    } else {
        container->layout()->addWidget(widget);
    }

    /* 3. 创建基础Qt3D对象（不涉及GL） */
    m_rootEntity = new Qt3DCore::QEntity();

    m_camera = m_view->camera();
    m_camera->setPosition(QVector3D(0, 20, 40));
    m_camera->setViewCenter(QVector3D(0, 0, 0));
    m_camera->lens()->setPerspectiveProjection(45.0f, 16.0f/9.0f, 0.1f, 1000.0f);

    m_camController = new Qt3DExtras::QOrbitCameraController(m_rootEntity);
    m_camController->setCamera(m_camera);

    // 先设置根实体以触发渲染初始化
    m_view->setRootEntity(m_rootEntity);

    /* 4. 创建动画定时器 */
    m_animationTimer = new QTimer(this);
    connect(m_animationTimer, &QTimer::timeout, this, &Scene3DManager::onAnimationFrame);

    /* 5. 使用延迟初始化（确保窗口已显示） */
    // +++ 关键修改：使用 QTimer 延迟初始化 +++
    QTimer::singleShot(500, this, &Scene3DManager::performDelayedInit);

    qDebug() << "[3D] Scene3DManager 构造完成，已安排延迟初始化";
}

Scene3DManager::~Scene3DManager()
{
    qDebug() << "[3D] Scene3DManager::~Scene3DManager()";
    stopAnimation();
    cleanup();
}

// scene3dmanager.cpp

void Scene3DManager::performDelayedInit()
{
    if (m_initialized) {
        qDebug() << "[3D] 已经初始化过，跳过";
        return;
    }

    qDebug() << "[3D] 执行延迟初始化...";

    // 检查窗口是否可见
    if (!m_view || !m_view->isVisible()) {
        qDebug() << "[3D] 窗口不可见，再次延迟初始化";
        QTimer::singleShot(500, this, &Scene3DManager::performDelayedInit);
        return;
    }

    try {
        qDebug() << "[3D] 开始创建基础场景...";
        setupBasicScene();

        qDebug() << "[3D] 开始设置光照...";
        setupLighting();

        // 设置渲染参数
        if (m_view && m_view->defaultFrameGraph())
        {
            m_view->defaultFrameGraph()->setClearColor(Qt::darkGray);
            m_view->renderSettings()->setRenderPolicy(
                Qt3DRender::QRenderSettings::OnDemand);
        }

        m_initialized = true;

        qDebug() << "[3D] 场景初始化完成！";
        emit sceneInitialized();  // 发送初始化完成信号

    } catch (const std::exception& e) {
        qCritical() << "[3D] 场景初始化异常:" << e.what();
        m_initialized = false;

        // 初始化失败，可以选择重试
        QTimer::singleShot(1000, this, &Scene3DManager::performDelayedInit);

    } catch (...) {
        qCritical() << "[3D] 场景初始化未知异常";
        m_initialized = false;
    }
}
// ============================================
// 清理和析构函数
// ============================================

void Scene3DManager::cleanup()
{
    qDebug() << "[3D] Scene3DManager::cleanup()";

    // 1. 停止并删除定时器
    if (m_animationTimer) {
        m_animationTimer->stop();
        m_animationTimer->deleteLater();
        m_animationTimer = nullptr;
    }

    // 2. 清理动态创建的实体
    cleanupDynamicEntities();

    // 3. 清理核心实体指针（由父对象自动管理内存）
    m_sunEntity = nullptr;
    m_cloudEntity = nullptr;
    m_pvPanelEntity = nullptr;
    m_groundEntity = nullptr;
    m_skyEntity = nullptr;
    m_rainEntity = nullptr;
    m_hazeEntity = nullptr;
    m_faultIndicator = nullptr;

    // 4. 清理组件指针
    m_groundTransform = nullptr;
    m_sunTransform = nullptr;
    m_panelTransform = nullptr;
    m_cloudTransform = nullptr;
    m_groundMaterial = nullptr;
    m_sunMaterial = nullptr;
    m_panelMaterial = nullptr;
    m_cloudMaterial = nullptr;

    // 5. 清理Qt3D资源
    if (m_view) {
        m_view->setRootEntity(nullptr);
        m_view->deleteLater();
        m_view = nullptr;
    }

    // 6. 清理其他资源
    m_rootEntity = nullptr;
    m_camera = nullptr;
    m_camController = nullptr;
    
    m_initialized = false;
}

void Scene3DManager::cleanupDynamicEntities()
{
    for (Qt3DCore::QEntity* entity : m_dynamicEntities) {
        if (entity) {
            entity->deleteLater();
        }
    }
    m_dynamicEntities.clear();
}

// ============================================
// 基础场景设置
// ============================================

void Scene3DManager::setupBasicScene()
{
    qDebug() << "[3D] setupBasicScene 开始...";
    
    if (!m_rootEntity) {
        qCritical() << "[3D] m_rootEntity 为空！";
        return;
    }

    // 1. 创建地面
    m_groundEntity = new Qt3DCore::QEntity(m_rootEntity);
    Qt3DExtras::QCuboidMesh* groundMesh = new Qt3DExtras::QCuboidMesh();
    groundMesh->setXExtent(100);
    groundMesh->setYExtent(0.1f);
    groundMesh->setZExtent(100);

    m_groundMaterial = new Qt3DExtras::QPhongMaterial();
    m_groundMaterial->setDiffuse(QColor(0x8B, 0x45, 0x13)); // 棕色

    m_groundTransform = new Qt3DCore::QTransform();
    m_groundTransform->setTranslation(QVector3D(0, -0.5, 0));

    m_groundEntity->addComponent(groundMesh);
    m_groundEntity->addComponent(m_groundMaterial);
    m_groundEntity->addComponent(m_groundTransform);

    qDebug() << "[3D] 地面创建完成";

    // 2. 创建太阳
    m_sunEntity = new Qt3DCore::QEntity(m_rootEntity);
    Qt3DExtras::QSphereMesh* sunMesh = new Qt3DExtras::QSphereMesh();
    sunMesh->setRadius(3);

    m_sunMaterial = new Qt3DExtras::QPhongMaterial();
    m_sunMaterial->setDiffuse(QColor(0xFD, 0xB8, 0x13)); // 金色
    m_sunMaterial->setSpecular(QColor(0xFF, 0xFF, 0xFF));
    m_sunMaterial->setShininess(100.0f);

    m_sunTransform = new Qt3DCore::QTransform();
    m_sunTransform->setTranslation(QVector3D(0, 30, -30));

    m_sunEntity->addComponent(sunMesh);
    m_sunEntity->addComponent(m_sunMaterial);
    m_sunEntity->addComponent(m_sunTransform);

    qDebug() << "[3D] 太阳创建完成";

    // 3. 创建光伏板
    m_pvPanelEntity = new Qt3DCore::QEntity(m_rootEntity);
    Qt3DExtras::QCuboidMesh* panelMesh = new Qt3DExtras::QCuboidMesh();
    panelMesh->setXExtent(20);
    panelMesh->setYExtent(0.1f);
    panelMesh->setZExtent(10);

    m_panelMaterial = new Qt3DExtras::QPhongMaterial();
    m_panelMaterial->setDiffuse(QColor(0x33, 0x33, 0x33)); // 深灰色
    m_panelMaterial->setSpecular(QColor(0x55, 0x55, 0x55));
    m_panelMaterial->setShininess(50.0f);

    m_panelTransform = new Qt3DCore::QTransform();
    m_panelTransform->setRotation(QQuaternion::fromAxisAndAngle(QVector3D(1, 0, 0), 30));
    m_panelTransform->setTranslation(QVector3D(0, 0.1, 0));

    m_pvPanelEntity->addComponent(panelMesh);
    m_pvPanelEntity->addComponent(m_panelMaterial);
    m_pvPanelEntity->addComponent(m_panelTransform);

    qDebug() << "[3D] 光伏板创建完成";
    qDebug() << "[3D] setupBasicScene 完成！";
}

// ============================================
// 光照设置
// ============================================

void Scene3DManager::setupLighting()
{
    qDebug() << "[3D] setupLighting 开始...";
    
    if (!m_rootEntity) {
        qCritical() << "[3D] m_rootEntity 为空！";
        return;
    }

    // 1. 环境光
    Qt3DRender::QDirectionalLight* ambientLight = new Qt3DRender::QDirectionalLight(m_rootEntity);
    ambientLight->setColor(QColor(0xFF, 0xFF, 0xFF));
    ambientLight->setIntensity(0.3f);
    ambientLight->setWorldDirection(QVector3D(0, -1, 0));

    // 2. 主方向光（模拟太阳光）
    Qt3DRender::QDirectionalLight* mainLight = new Qt3DRender::QDirectionalLight(m_rootEntity);
    mainLight->setColor(QColor(0xFF, 0xF0, 0xE0)); // 温暖的阳光色
    mainLight->setIntensity(1.0f);
    mainLight->setWorldDirection(QVector3D(0.5, -1, -0.5));

    // 3. 太阳点光源（用于特殊效果）
    if (m_sunEntity) {
        Qt3DRender::QPointLight* sunLight = new Qt3DRender::QPointLight();
        sunLight->setColor(QColor(0xFD, 0xB8, 0x13));
        sunLight->setIntensity(1.5f);

        Qt3DCore::QTransform* lightTransform = new Qt3DCore::QTransform();
        lightTransform->setTranslation(QVector3D(0, 30, -30));

        Qt3DCore::QEntity* lightEntity = new Qt3DCore::QEntity(m_sunEntity);
        lightEntity->addComponent(sunLight);
        lightEntity->addComponent(lightTransform);

        m_dynamicEntities.append(lightEntity);
    }
    
    qDebug() << "[3D] setupLighting 完成";
}

// ============================================
// 场景加载和设置函数
// ============================================

void Scene3DManager::loadScenarioScene(const QString& scenarioType)
{
    qDebug() << "[3D] loadScenarioScene:" << scenarioType;

    // 检查基础场景是否已初始化
    if (!m_initialized) {
        qWarning() << "[3D] 场景未初始化，等待初始化完成...";

        // 保存场景ID，等待初始化完成后加载
        static QString pendingScenario;
        pendingScenario = scenarioType;

        // 连接初始化完成信号（只连接一次）
        static bool connected = false;
        if (!connected) {
            connected = true;
            connect(this, &Scene3DManager::sceneInitialized, this, [this]() {
                if (!pendingScenario.isEmpty()) {
                    QString toLoad = pendingScenario;
                    pendingScenario.clear();

                    qDebug() << "[3D] 初始化完成，加载待处理场景:" << toLoad;
                    QTimer::singleShot(100, this, [this, toLoad]() {
                        loadScenarioScene(toLoad);
                    });
                }
            });
        }
        return;
    }

    // 再次检查关键对象
    if (!m_groundEntity || !m_sunEntity || !m_pvPanelEntity) {
        qWarning() << "[3D] 基础实体未创建，延迟加载场景...";
        QTimer::singleShot(500, this, [this, scenarioType]() {
            loadScenarioScene(scenarioType);
        });
        return;
    }

    m_currentScenario = scenarioType;

    try {
        // 清理当前场景
        resetScene();

        // 根据场景类型加载特定场景
        if (scenarioType == "SCENE_01") {
            setupClearSkyScene();
        } else if (scenarioType == "SCENE_02") {
            setupCloudShadowScene();
        } else if (scenarioType == "SCENE_03") {
            setupMultiCloudScene();
        } else if (scenarioType == "SCENE_04") {
            setupHazeScene();
        } else if (scenarioType == "SCENE_05") {
            setupHighTempScene();
        } else if (scenarioType == "SCENE_06") {
            setupRainScene();
        } else if (scenarioType == "SCENE_07") {
            setupPollutionScene();
        } else if (scenarioType == "SCENE_08") {
            setupFaultScene();
        } else if (scenarioType == "SCENE_09") {
            setupGridEventScene();
        } else if (scenarioType == "SCENE_10") {
            setupComplexScene();
        } else {
            qWarning() << "[3D] 未知的场景类型:" << scenarioType;
            setupClearSkyScene();
        }

        // 请求更新视图
        if (m_view) {
            m_view->requestUpdate();
        }

        qDebug() << "[3D] 场景加载完成:" << scenarioType;

    } catch (const std::exception& e) {
        qCritical() << "[3D] 加载场景异常:" << e.what();
    }
}
// ============================================
// 场景重置
// ============================================

void Scene3DManager::resetScene()
{
    qDebug() << "[3D] resetScene()";

    if (!m_initialized) {
        qDebug() << "[3D] resetScene: 未初始化，跳过";
        return;
    }

    // 清理动态实体
    cleanupDynamicEntities();

    // 重置云层
    if (m_cloudEntity) {
        m_cloudEntity->deleteLater();
        m_cloudEntity = nullptr;
        m_cloudTransform = nullptr;
        m_cloudMaterial = nullptr;
    }

    // 重置雨层
    if (m_rainEntity) {
        m_rainEntity->deleteLater();
        m_rainEntity = nullptr;
    }

    // 重置雾霾
    if (m_hazeEntity) {
        m_hazeEntity->deleteLater();
        m_hazeEntity = nullptr;
    }

    // 重置故障指示器
    if (m_faultIndicator) {
        m_faultIndicator->deleteLater();
        m_faultIndicator = nullptr;
    }

    // 恢复基础场景状态
    if (m_sunMaterial) {
        m_sunMaterial->setDiffuse(QColor(0xFD, 0xB8, 0x13));
    }
    if (m_panelMaterial) {
        m_panelMaterial->setDiffuse(QColor(0x33, 0x33, 0x33));
    }
    if (m_sunTransform) {
        m_sunTransform->setTranslation(QVector3D(0, 30, -30));
    }

    qDebug() << "[3D] resetScene 完成";
}

// ============================================
// SCENE_01: 晴朗天气场景
// ============================================

void Scene3DManager::setupClearSkyScene()
{
    qDebug() << "[3D] setupClearSkyScene()";

    // 空指针检查
    if (!m_sunMaterial || !m_panelMaterial) {
        qWarning() << "[3D] 材质未初始化，无法设置晴朗场景";
        return;
    }

    // 晴朗天气只需要基本场景
    // 调整光照强度
    m_sunMaterial->setDiffuse(QColor(0xFF, 0xDB, 0x58)); // 更亮的金色

    // 调整光伏板为正常颜色
    m_panelMaterial->setDiffuse(QColor(0x33, 0x33, 0x33));
    
    qDebug() << "[3D] 晴朗天气场景设置完成";
}

// ============================================
// SCENE_02: 云阴影场景
// ============================================

void Scene3DManager::setupCloudShadowScene()
{
    qDebug() << "[3D] setupCloudShadowScene()";

    if (!m_rootEntity) {
        qWarning() << "[3D] 根实体未初始化";
        return;
    }

    // 清理旧云层
    if (m_cloudEntity) {
        m_cloudEntity->deleteLater();
        m_cloudEntity = nullptr;
    }

    // 创建云层实体
    m_cloudEntity = new Qt3DCore::QEntity(m_rootEntity);

    // 云层网格（使用立方体模拟云）
    Qt3DExtras::QCuboidMesh* cloudMesh = new Qt3DExtras::QCuboidMesh();
    cloudMesh->setXExtent(30);
    cloudMesh->setYExtent(1);  // 云层厚度
    cloudMesh->setZExtent(20);

    // 云层材质 - 使用带透明度的颜色
    m_cloudMaterial = new Qt3DExtras::QPhongMaterial();
    QColor cloudColor(0xAA, 0xAA, 0xAA);  // 灰色
    cloudColor.setAlphaF(0.7f);           // 设置透明度为0.7
    m_cloudMaterial->setDiffuse(cloudColor);
    m_cloudMaterial->setSpecular(QColor(0xFF, 0xFF, 0xFF));
    m_cloudMaterial->setShininess(30.0f);

    // 云层变换
    m_cloudTransform = new Qt3DCore::QTransform();
    m_cloudTransform->setTranslation(QVector3D(-50, 15, 0));

    // 添加组件到云实体
    m_cloudEntity->addComponent(cloudMesh);
    m_cloudEntity->addComponent(m_cloudMaterial);
    m_cloudEntity->addComponent(m_cloudTransform);
    
    qDebug() << "[3D] 云阴影场景设置完成";
}

// ============================================
// SCENE_03: 多云场景
// ============================================

void Scene3DManager::setupMultiCloudScene()
{
    qDebug() << "[3D] setupMultiCloudScene()";

    if (!m_rootEntity) {
        qWarning() << "[3D] 根实体未初始化";
        return;
    }

    // 创建5个云层实体
    for (int i = 0; i < 5; i++) {
        Qt3DCore::QEntity* cloud = new Qt3DCore::QEntity(m_rootEntity);
        Qt3DExtras::QCuboidMesh* cloudMesh = new Qt3DExtras::QCuboidMesh();

        // 随机大小
        float width = 20 + (qrand() % 10);
        float height = 0.5f + (qrand() % 5) * 0.1f;
        float depth = 15 + (qrand() % 10);

        cloudMesh->setXExtent(width);
        cloudMesh->setYExtent(height);
        cloudMesh->setZExtent(depth);

        // 云层材质 - 使用带透明度的颜色
        Qt3DExtras::QPhongMaterial* cloudMaterial = new Qt3DExtras::QPhongMaterial();
        QColor cloudColor(0xAA, 0xAA, 0xAA);
        cloudColor.setAlphaF(0.6f);  // 透明度0.6
        cloudMaterial->setDiffuse(cloudColor);

        // 随机位置
        Qt3DCore::QTransform* cloudTransform = new Qt3DCore::QTransform();
        float x = -50 + (qrand() % 100);
        float y = 15 + (qrand() % 5);
        float z = -20 + (qrand() % 40);
        cloudTransform->setTranslation(QVector3D(x, y, z));

        // 添加到实体
        cloud->addComponent(cloudMesh);
        cloud->addComponent(cloudMaterial);
        cloud->addComponent(cloudTransform);

        // 记录到动态实体列表以便清理
        m_dynamicEntities.append(cloud);
    }
    
    qDebug() << "[3D] 多云场景设置完成";
}

// ============================================
// SCENE_04: 雾霾场景
// ============================================

void Scene3DManager::setupHazeScene()
{
    qDebug() << "[3D] setupHazeScene()";

    if (!m_rootEntity) {
        qWarning() << "[3D] 根实体未初始化";
        return;
    }

    // 清理旧雾霾层
    if (m_hazeEntity) {
        m_hazeEntity->deleteLater();
        m_hazeEntity = nullptr;
    }

    // 创建雾霾层（半透明大立方体）
    m_hazeEntity = new Qt3DCore::QEntity(m_rootEntity);

    Qt3DExtras::QCuboidMesh* hazeMesh = new Qt3DExtras::QCuboidMesh();
    hazeMesh->setXExtent(80);
    hazeMesh->setYExtent(20);
    hazeMesh->setZExtent(80);

    Qt3DExtras::QPhongMaterial* hazeMaterial = new Qt3DExtras::QPhongMaterial();
    QColor hazeColor(0xBB, 0xAA, 0x88);  // 黄褐色
    hazeColor.setAlphaF(0.3f);
    hazeMaterial->setDiffuse(hazeColor);
    hazeMaterial->setAmbient(hazeColor);

    Qt3DCore::QTransform* hazeTransform = new Qt3DCore::QTransform();
    hazeTransform->setTranslation(QVector3D(0, 10, 0));

    m_hazeEntity->addComponent(hazeMesh);
    m_hazeEntity->addComponent(hazeMaterial);
    m_hazeEntity->addComponent(hazeTransform);

    // 降低太阳亮度
    if (m_sunMaterial) {
        m_sunMaterial->setDiffuse(QColor(0xCC, 0x99, 0x66));
    }
    
    qDebug() << "[3D] 雾霾场景设置完成";
}

// ============================================
// SCENE_05: 高温场景
// ============================================

void Scene3DManager::setupHighTempScene()
{
    qDebug() << "[3D] setupHighTempScene()";

    if (!m_sunMaterial || !m_panelMaterial) {
        qWarning() << "[3D] 材质未初始化";
        return;
    }

    // 增强太阳亮度
    m_sunMaterial->setDiffuse(QColor(0xFF, 0xAA, 0x00)); // 橙红色

    // 光伏板颜色变深（模拟高温）
    m_panelMaterial->setDiffuse(QColor(0x44, 0x33, 0x33));

    // 添加热浪效果（可选）
    // 这里可以添加粒子系统或者着色器效果
    
    qDebug() << "[3D] 高温场景设置完成";
}

// ============================================
// SCENE_06: 降雨场景
// ============================================

void Scene3DManager::setupRainScene()
{
    qDebug() << "[3D] setupRainScene()";

    if (!m_rootEntity) {
        qWarning() << "[3D] 根实体未初始化";
        return;
    }

    // 清理旧雨层
    if (m_rainEntity) {
        m_rainEntity->deleteLater();
        m_rainEntity = nullptr;
    }

    // 创建雨云
    m_rainEntity = new Qt3DCore::QEntity(m_rootEntity);

    Qt3DExtras::QCuboidMesh* rainCloudMesh = new Qt3DExtras::QCuboidMesh();
    rainCloudMesh->setXExtent(60);
    rainCloudMesh->setYExtent(2);
    rainCloudMesh->setZExtent(60);

    Qt3DExtras::QPhongMaterial* rainCloudMaterial = new Qt3DExtras::QPhongMaterial();
    QColor rainColor(0x66, 0x66, 0x88);
    rainColor.setAlphaF(0.8f);
    rainCloudMaterial->setDiffuse(rainColor);

    Qt3DCore::QTransform* rainTransform = new Qt3DCore::QTransform();
    rainTransform->setTranslation(QVector3D(0, 25, 0));

    m_rainEntity->addComponent(rainCloudMesh);
    m_rainEntity->addComponent(rainCloudMaterial);
    m_rainEntity->addComponent(rainTransform);

    // 创建多个雨滴实体（简化版）
    for (int i = 0; i < 20; i++) {
        Qt3DCore::QEntity* raindrop = new Qt3DCore::QEntity(m_rootEntity);
        
        Qt3DExtras::QCuboidMesh* dropMesh = new Qt3DExtras::QCuboidMesh();
        dropMesh->setXExtent(0.1f);
        dropMesh->setYExtent(1.0f);
        dropMesh->setZExtent(0.1f);

        Qt3DExtras::QPhongMaterial* dropMaterial = new Qt3DExtras::QPhongMaterial();
        dropMaterial->setDiffuse(QColor(0xAA, 0xCC, 0xFF, 128));

        Qt3DCore::QTransform* dropTransform = new Qt3DCore::QTransform();
        float x = -30 + (qrand() % 60);
        float y = 5 + (qrand() % 20);
        float z = -30 + (qrand() % 60);
        dropTransform->setTranslation(QVector3D(x, y, z));

        raindrop->addComponent(dropMesh);
        raindrop->addComponent(dropMaterial);
        raindrop->addComponent(dropTransform);

        m_dynamicEntities.append(raindrop);
    }
    
    qDebug() << "[3D] 降雨场景设置完成";
}

// ============================================
// SCENE_07: 污染场景
// ============================================

void Scene3DManager::setupPollutionScene()
{
    qDebug() << "[3D] setupPollutionScene()";

    // 类似雾霾场景
    setupHazeScene();

    // 光伏板表面颜色变深（模拟积尘）
    if (m_panelMaterial) {
        m_panelMaterial->setDiffuse(QColor(0x55, 0x44, 0x33));
    }
    
    qDebug() << "[3D] 污染场景设置完成";
}

// ============================================
// SCENE_08: 故障场景
// ============================================

void Scene3DManager::setupFaultScene()
{
    qDebug() << "[3D] setupFaultScene()";

    if (!m_rootEntity || !m_panelMaterial) {
        qWarning() << "[3D] 实体或材质未初始化";
        return;
    }

    // 清理旧故障指示器
    if (m_faultIndicator) {
        m_faultIndicator->deleteLater();
        m_faultIndicator = nullptr;
    }

    // 创建故障指示器（红色球体）
    m_faultIndicator = new Qt3DCore::QEntity(m_rootEntity);

    Qt3DExtras::QSphereMesh* faultMesh = new Qt3DExtras::QSphereMesh();
    faultMesh->setRadius(1.5f);

    Qt3DExtras::QPhongMaterial* faultMaterial = new Qt3DExtras::QPhongMaterial();
    faultMaterial->setDiffuse(QColor(0xFF, 0x00, 0x00)); // 红色
    faultMaterial->setAmbient(QColor(0xFF, 0x33, 0x33));

    Qt3DCore::QTransform* faultTransform = new Qt3DCore::QTransform();
    faultTransform->setTranslation(QVector3D(10, 2, 0)); // 光伏板旁边

    m_faultIndicator->addComponent(faultMesh);
    m_faultIndicator->addComponent(faultMaterial);
    m_faultIndicator->addComponent(faultTransform);

    // 光伏板部分区域变暗
    m_panelMaterial->setDiffuse(QColor(0x22, 0x11, 0x11));
    
    qDebug() << "[3D] 故障场景设置完成";
}

// ============================================
// SCENE_09: 电网事件场景
// ============================================

void Scene3DManager::setupGridEventScene()
{
    qDebug() << "[3D] setupGridEventScene()";

    if (!m_rootEntity) {
        qWarning() << "[3D] 根实体未初始化";
        return;
    }

    // 创建电网连接指示器（蓝色立方体）
    Qt3DCore::QEntity* gridIndicator = new Qt3DCore::QEntity(m_rootEntity);

    Qt3DExtras::QCuboidMesh* gridMesh = new Qt3DExtras::QCuboidMesh();
    gridMesh->setXExtent(2);
    gridMesh->setYExtent(4);
    gridMesh->setZExtent(2);

    Qt3DExtras::QPhongMaterial* gridMaterial = new Qt3DExtras::QPhongMaterial();
    gridMaterial->setDiffuse(QColor(0x00, 0x88, 0xFF)); // 蓝色
    gridMaterial->setSpecular(QColor(0xFF, 0xFF, 0xFF));

    Qt3DCore::QTransform* gridTransform = new Qt3DCore::QTransform();
    gridTransform->setTranslation(QVector3D(15, 2, 0));

    gridIndicator->addComponent(gridMesh);
    gridIndicator->addComponent(gridMaterial);
    gridIndicator->addComponent(gridTransform);

    m_dynamicEntities.append(gridIndicator);
    
    qDebug() << "[3D] 电网事件场景设置完成";
}

// ============================================
// SCENE_10: 复杂场景
// ============================================

void Scene3DManager::setupComplexScene()
{
    qDebug() << "[3D] setupComplexScene()";

    // 组合多个场景元素
    setupMultiCloudScene();  // 多云
    setupHighTempScene();    // 高温
    
    // 添加额外的视觉效果
    // ...
    
    qDebug() << "[3D] 复杂场景设置完成";
}

// ============================================
// 仿真状态更新
// ============================================

void Scene3DManager::updateSimulationState(const QJsonObject& state)
{
    if (!m_initialized) {
        return;
    }

    QString sceneType = state["sceneType"].toString();

    // 根据场景类型更新不同的元素
    if (sceneType == "SCENE_02" || sceneType == "SCENE_03") {
        // 云阴影场景 - 更新云位置
        if (m_cloudTransform && state.contains("cloudPosition")) {
            double cloudPos = state["cloudPosition"].toDouble();
            m_cloudTransform->setTranslation(QVector3D(cloudPos, 15, 0));
        }

        // 更新云透明度
        if (m_cloudMaterial && state.contains("cloudTransparency")) {
            double transparency = state["cloudTransparency"].toDouble();
            QColor cloudColor = m_cloudMaterial->diffuse();
            cloudColor.setAlphaF(transparency);
            m_cloudMaterial->setDiffuse(cloudColor);
        }
    }

    if (sceneType == "SCENE_01" || sceneType.isEmpty()) {
        // 晴朗天气 - 更新太阳位置
        if (m_sunTransform) {
            double sunX = state["sunPositionX"].toDouble(0);
            double sunY = state["sunPositionY"].toDouble(30);
            double sunZ = state["sunPositionZ"].toDouble(-30);
            m_sunTransform->setTranslation(QVector3D(sunX, sunY, sunZ));
        }
    }

    if (sceneType == "SCENE_05") {
        // 高温场景 - 更新热斑效果
        if (state["hasHotspot"].toBool() && m_panelMaterial) {
            // 添加热斑视觉效果
            m_panelMaterial->setDiffuse(QColor(0x66, 0x33, 0x33));
        }
    }

    // 请求刷新视图
    if (m_view) {
        m_view->requestUpdate();
    }
}

// ============================================
// 动画控制
// ============================================

void Scene3DManager::startAnimation()
{
    if (!m_initialized) {
        qWarning() << "[3D] 场景未初始化，无法启动动画";
        return;
    }

    qDebug() << "[3D] 启动动画";
    m_animationTimer->start(16); // ~60 FPS
}

void Scene3DManager::stopAnimation()
{
    qDebug() << "[3D] 停止动画";
    if (m_animationTimer) {
        m_animationTimer->stop();
    }
}

void Scene3DManager::onAnimationFrame()
{
    // 动画帧更新逻辑
    static int frameCount = 0;
    frameCount++;

    QJsonObject frameData;
    frameData["frame"] = frameCount;
    frameData["time"] = QDateTime::currentDateTime().toString("HH:mm:ss");

    // 根据当前场景更新动画
    if (m_currentScenario == "SCENE_02" && m_cloudTransform) {
        // 云移动动画
        QVector3D pos = m_cloudTransform->translation();
        pos.setX(pos.x() + 0.1f);
        if (pos.x() > 50) {
            pos.setX(-50);
        }
        m_cloudTransform->setTranslation(pos);

        frameData["cloudPosition"] = pos.x();
    }

    if (m_currentScenario == "SCENE_06") {
        // 雨滴下落动画
        for (Qt3DCore::QEntity* entity : m_dynamicEntities) {
            Qt3DCore::QTransform* transform = nullptr;
            for (auto* component : entity->components()) {
                transform = qobject_cast<Qt3DCore::QTransform*>(component);
                if (transform) break;
            }

            if (transform) {
                QVector3D pos = transform->translation();
                pos.setY(pos.y() - 0.2f);
                if (pos.y() < 0) {
                    pos.setY(25);
                }
                transform->setTranslation(pos);
            }
        }
    }

    // 发送动画帧更新信号
    emit animationFrameUpdated(frameData);

    // 请求刷新视图
    if (m_view) {
        m_view->requestUpdate();
    }
}
