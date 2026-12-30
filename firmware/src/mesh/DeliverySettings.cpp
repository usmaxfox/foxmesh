#include "DeliverySettings.h"
#include "FSCommon.h"
#include "SPILock.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

static DeliverySettings settings;
static bool loaded = false;
static const char *DELIVERY_FILE = "/prefs/delivery.cfg";

DeliverySettings &deliverySettings()
{
    if (!loaded)
        deliverySettingsLoad();
    return settings;
}

void deliverySettingsLoad()
{
    loaded = true;
#ifdef FSCom
    concurrency::LockGuard g(spiLock);
    auto f = FSCom.open(DELIVERY_FILE, FILE_O_READ);
    if (!f)
        return;
    char buf[128] = {0};
    f.read((uint8_t *)buf, sizeof(buf) - 1);
    f.close();
    int enabled = 1, interval = 5, giveUp = 2;
    if (sscanf(buf, "%d %d %d", &enabled, &interval, &giveUp) == 3) {
        settings.retryEnabled = enabled != 0;
        if (interval == 1 || interval == 5 || interval == 10 || interval == 30 || interval == 60)
            settings.intervalMin = interval;
        if (giveUp == 1 || giveUp == 2 || giveUp == 6 || giveUp == 24)
            settings.giveUpHours = giveUp;
    }
#endif
}

void deliverySettingsSave()
{
    loaded = true;
#ifdef FSCom
    concurrency::LockGuard g(spiLock);
    FSCom.mkdir("/prefs");
    auto f = FSCom.open(DELIVERY_FILE, FILE_O_WRITE);
    if (!f)
        return;
    char buf[64];
    snprintf(buf, sizeof(buf), "%d %u %u\n", settings.retryEnabled ? 1 : 0, settings.intervalMin, settings.giveUpHours);
    f.write((const uint8_t *)buf, strlen(buf));
    f.close();
#endif
}
