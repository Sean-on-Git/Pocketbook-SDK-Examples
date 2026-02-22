#include "screensizeprovider.h"

#include <common_utilities/einkinterface.h>

ScreenSizeProvider::ScreenSizeProvider(QObject *parent)
    : QObject(parent),
      m_screenWidth(::ScreenWidth()),
      m_screenHeight(::ScreenHeight()),
      m_ivHandle(pocketbook::utilities::einkPlatform()
                 ->addHandlerForInkvewEvents([this](int eventType, int, int){
    if(eventType == EVT_ORIENTATION) {
        setScreenWidth(::ScreenWidth());
        setScreenHeight(::ScreenHeight());
    }
})) {}

ScreenSizeProvider::~ScreenSizeProvider()
{
    using pocketbook::utilities::einkPlatform;
    einkPlatform()->removeHandlerForInkvewEvents(m_ivHandle);
}

void ScreenSizeProvider::setScreenWidth(int v)
{
    if(m_screenWidth == v) return;
    m_screenWidth = v;
    emit screenWidthChanged(v);
}

void ScreenSizeProvider::setScreenHeight(int v)
{
    if(m_screenHeight == v) return;
    m_screenHeight = v;
    emit screenHeightChanged(v);
}
