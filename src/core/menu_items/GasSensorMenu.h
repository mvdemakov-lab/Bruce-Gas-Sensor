#ifndef __GAS_SENSOR_MENU_H__
#define __GAS_SENSOR_MENU_H__

#include <MenuItemInterface.h>
#include "m5_unit_mq.hpp"

/**
 * Unit MQ gas sensor application for M5StickC PLUS2.
 *
 * Grove I2C:
 *   SDA = GPIO32
 *   SCL = GPIO33
 *
 * Thresholds are intentionally kept as the values validated during
 * the standalone prototype:
 *   baseline = 27 ADC
 *   warning  = 36 ADC
 *   alarm    = 41 ADC for 5 seconds
 */
class GasSensorMenu : public MenuItemInterface {
public:
    GasSensorMenu() : MenuItemInterface("Gas Sensor") {}

    void optionsMenu(void) override;
    void drawIcon(float scale) override;

    bool hasTheme() override { return false; }
    const String& themePath() override {
        static const String empty = "";
        return empty;
    }

private:
    void runSensor();
};

#endif // __GAS_SENSOR_MENU_H__
