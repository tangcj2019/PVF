#include "pvfsim_configandexe_dlg.h"
#include "ui_pvfsim_configandexe_dlg.h"
#include <QVBoxLayout>
#include <QMessageBox>
#include <QTimer>
#include <QJsonObject>
#include <QShowEvent>

void pvfsim_configandexe_dlg::update3DScene(const QJsonObject& state)
{
    if (m_scene3DManager) {
        m_scene3DManager->updateSimulationState(state);
    }
}

void pvfsim_configandexe_dlg::start3DAnimation()
{
    if (m_scene3DManager) {
        m_scene3DManager->startAnimation();
    }
}

void pvfsim_configandexe_dlg::stop3DAnimation()
{
    if (m_scene3DManager) {
        m_scene3DManager->stopAnimation();
    }
}

void pvfsim_configandexe_dlg::reset3DScene()
{
    if (m_scene3DManager) {
        m_scene3DManager->resetScene();
    }
}

void pvfsim_configandexe_dlg::onResultTabChanged(int index)
{
    if (index != ui->tabResults->indexOf(ui->tab3DView)) {
        return;
    }
    static bool firstTimeInit = true;
    if (!firstTimeInit) {
        return;
    }
    firstTimeInit = false;
    try {
        if (!ui->tab3DView->layout()) {
            QVBoxLayout *lay = new QVBoxLayout(ui->tab3DView);
            lay->setContentsMargins(0, 0, 0, 0);
        }
        if (m_scene3DManager) {
            disconnect(m_scene3DManager, nullptr, this, nullptr);
            m_scene3DManager->deleteLater();
            m_scene3DManager = nullptr;
        }
        m_scene3DManager = new Scene3DManager(ui->tab3DView, this);
        if (!m_scene3DManager) {
            QMessageBox::warning(this, "3D初始化失败", "无法创建3D场景管理器，请检查系统环境。");
            return;
        }
        connect(m_scene3DManager, &Scene3DManager::sceneInitialized, this, &pvfsim_configandexe_dlg::on3DSceneInitialized, Qt::QueuedConnection);
        connect(m_scene3DManager, &Scene3DManager::animationFrameUpdated, this, &pvfsim_configandexe_dlg::onAnimationFrameUpdated);
        if (!m_currentTemplateId.isEmpty()) {
            m_pending3DSceneId = m_currentTemplateId;
        }
        appendInfoLog("3D场景管理器创建成功，等待初始化完成...");
    } catch (...) {
        m_scene3DManager = nullptr;
        m_3DSceneReady = false;
    }
}

void pvfsim_configandexe_dlg::on3DSceneInitialized()
{
    m_3DSceneReady = true;
    appendInfoLog("3D场景初始化完成！");
    if (!m_pending3DSceneId.isEmpty() && m_scene3DManager) {
        m_scene3DManager->loadScenarioScene(m_pending3DSceneId);
        m_pending3DSceneId.clear();
    }
}

void pvfsim_configandexe_dlg::onAnimationFrameUpdated(const QJsonObject& frameData)
{
    if (frameData.contains("irradiance")) {
        double irradiance = frameData["irradiance"].toDouble();
        Q_UNUSED(irradiance);
    }
    update3DScene(frameData);
    appendInfoLog(tr("3D动画更新: %1").arg(frameData["time"].toString()));
}

void pvfsim_configandexe_dlg::do3DInitOnce()
{
    static bool once = false;
    if (once) return;
    once = true;
    QTimer::singleShot(1000, this, [this]() {
        if (!ui->tab3DView->layout()) {
            QVBoxLayout *lay = new QVBoxLayout(ui->tab3DView);
            lay->setContentsMargins(0, 0, 0, 0);
        }
        if (m_scene3DManager) {
            m_scene3DManager->deleteLater();
            m_scene3DManager = nullptr;
        }
        m_scene3DManager = new Scene3DManager(ui->tab3DView, this);
        connect(m_scene3DManager, &Scene3DManager::animationFrameUpdated,
                this, &pvfsim_configandexe_dlg::onAnimationFrameUpdated);
        if (!m_currentTemplateId.isEmpty()) {
            setupScenario3DScene(m_currentTemplateId);
        }
        appendInfoLog("3D场景管理器创建成功");
    });
}

void pvfsim_configandexe_dlg::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
}

void pvfsim_configandexe_dlg::setupScenario3DScene(const QString& templateId)
{
    if (!m_scene3DManager) return;
    m_scene3DManager->loadScenarioScene(templateId);
}

