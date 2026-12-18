#ifndef HS02A_H
#define HS02A_H
/* Independent research model. No GPIO, timers, flash access or heater driver. */
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint16_t cal[3];       /* raw low halfwords at settings +88, +92, +96 */
    unsigned power_setting;
    double correction;
    bool roll;
} HsSettings;

typedef struct {
    float window[40], sum;
    unsigned index;
    int internal_target;
    double previous, older;
    unsigned start_count;
    bool start_active;
} HsState;

typedef struct {
    double raw_c, filtered_c, corrected_c, display_c, volts;
    unsigned profile, cap, command;
    bool roll, high_adc, valid;
} HsResult;

HsSettings hs_defaults(void);
double hs_curve(unsigned adc, const HsSettings *s, bool literal_branch);
double hs_vbus(unsigned adc);
unsigned hs_profile(double volts);
unsigned hs_power_cap(unsigned profile, unsigned setting);
double hs_display(double temperature, int target, int previous_display);
HsResult hs_step(HsState *state, const HsSettings *s, unsigned tip_adc,
                 unsigned bus_adc, int target, int previous_display);
#endif
