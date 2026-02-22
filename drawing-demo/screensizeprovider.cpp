#include "screensizeprovider.h"

#include <common_utilities/einkinterface.h>

ScreenSizeProvider::ScreenSizeProvider(QObject *parent)
    : QObject(parent),
      m_screenWidth(::ScreenWidth()),
      m_screenHeight(::ScreenHeight())
{
}

ScreenSizeProvider::~ScreenSizeProvider()
{
}

