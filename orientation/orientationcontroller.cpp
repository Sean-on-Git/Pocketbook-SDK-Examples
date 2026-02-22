#include "orientationcontroller.h"

#include <common_utilities/einkinterface.h>
#include <QDebug>
#include <QTimer>

OrientationController::OrientationController(QObject *parent)
    : QObject(parent), m_orientation(Orientation(::GetOrientation())),
      m_ivHandle(pocketbook::utilities::einkPlatform()->addHandlerForInkvewEvents(
          [this](int eventType, int arg0, int) {
              qDebug() << "Event received:" << eventType;
              if (eventType == EVT_ORIENTATION) {
                  const auto ori = Orientation(
                      arg0); // if eventType == EVT_ORIENTATION then arg0 is orientation enum

                  qDebug() << "Orientation event received: orientation: " << ori;
                  rotateViewPortToOrientation(ori);
                  setOrientation(ori);
              }
          }))
{}

OrientationController::~OrientationController()
{
    using pocketbook::utilities::einkPlatform;
    einkPlatform()->removeHandlerForInkvewEvents(m_ivHandle);
}

void OrientationController::rotateViewPortToOrientation(
    OrientationController::Orientation orientation)
{
    using pocketbook::utilities::einkPlatform;
    einkPlatform()->setAllowRedraw(false);
    ::SendEvent(::GetEventHandler(), EVT_CALLBACK, EVT_ORIENTATION, orientation);
    /// wait until Qml do its layouting
    QTimer::singleShot(500, this, []() { einkPlatform()->setAllowRedrawEx(true, true); });
}

void OrientationController::setOrientation(Orientation v)
{
    if(m_orientation == v) return;
    m_orientation = v;
    emit orientationChanged(v);
}
