/* LIBERO CS 4.34, independent model of the numerical path at 0802BAA2.
   Input is the accumulated ADC reading, not an ordinary 12-bit conversion.
   No hardware initialization, range alarms or sensor fault handling here.
   Test the sensor against a calibrated reference before relying on readings. */
#include <stdint.h>
#include <math.h>

uint16_t libero_adc_to_code(uint16_t x)
{
    if (x > 65520u) return UINT16_MAX; /* outside model */
    if (x == 65520u) return 0; /* full scale, observed by emulation */
    float ohms = (20000.0f * x) / (65520.0f - x);
    if (ohms < 0.1f) ohms = 0.1f;
    const double l = log((double)ohms);
    const double inverse = 0.001150682 + 0.0002312696*l + 9.30711e-8*l*l*l;
    const float kelvin = (float)(1.0 / inverse);
    const double code = round(10.0 * kelvin);
    return code >= 4095.0 ? 4095u : (uint16_t)code;
}

/* Mode 4 uses 273.2. Caller must check error flags and apply profile limits.
   This returns the value before the LCD rounds and selects decimal places. */
float libero_display_value(uint16_t packed, int fahrenheit)
{
    const float kelvin = (float)(packed & 0x0fff) / 10.0f;
    const double c = (double)kelvin - 273.2;
    return (float)(fahrenheit ? c * 1.8 + 32.0 : c);
}
