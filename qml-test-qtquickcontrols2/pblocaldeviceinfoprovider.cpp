#include "pblocaldeviceinfoprovider.h"

#include <inkview.h>

#include <common_utilities/einkinterface.h>

using namespace pocketbook::utilities;

LocalDeviceInfoProvider &LocalDeviceInfoProvider::Instance()
{
    static LocalDeviceInfoProvider *this_ = nullptr;
    if (!this_) {
        this_ = new LocalDeviceInfoProvider();
    }
    return *this_;
}

LocalDeviceInfoProvider::LocalDeviceInfoProvider()
{
}

LocalDeviceInfoProvider::~LocalDeviceInfoProvider()
{
}

int LocalDeviceInfoProvider::screenWidth() const
{
    return ::ScreenWidth();
}

int LocalDeviceInfoProvider::screenHeight() const
{
    return ::ScreenHeight();
}

int LocalDeviceInfoProvider::panelHeight() const
{
    return ::PanelHeight();
}


void LocalDeviceInfoProvider::enterA2onFlick(int x, int y, int w, int h)
{
    einkPlatform()->a2ForFlick({x, y, w, h, 0});
}

void LocalDeviceInfoProvider::enterA2onPinch(int x, int y, int w, int h)
{
    einkPlatform()->a2ForPinch({x, y, w, h, 0});
}

void LocalDeviceInfoProvider::enterA2forRegion(int x, int y, int w, int h)
{
    einkPlatform()->enterA2ForRegion({x, y, w, h, 0});
}

void LocalDeviceInfoProvider::exitA2()
{
    einkPlatform()->leaveA2();
}

bool LocalDeviceInfoProvider::isInA2()
{
    return einkPlatform()->isInA2();
}

int LocalDeviceInfoProvider::getDpi()
{
    if (dpi_ == -1)
        dpi_ = get_screen_dpi();
    return dpi_;
}

double LocalDeviceInfoProvider::getScaleFactor()
{
    if (scale_factor_ == -1)
        scale_factor_ = get_screen_scale_factor();
    return scale_factor_;
}

int LocalDeviceInfoProvider::getScreenWidth()
{
    return ::ScreenWidth();
}

int LocalDeviceInfoProvider::getScreenHeight()
{
    return ::ScreenHeight();
}

int LocalDeviceInfoProvider::getPanelHeight() {
    return ::PanelHeight();
}
