#include "hs02a.h"
#include <math.h>

HsSettings hs_defaults(void) {
    /* 0x0800E786 and 0x0800E79E. Correction is a caller input. */
    return (HsSettings){{32768,32768,32768},65,0,true};
}

double hs_vbus(unsigned adc) {
    return adc <= 4095 ? adc * 3.3 / 4096.0 * 11.0 : NAN;
}

/* 0x080073F0. The default reproduces the unusual equality case.
 * Invalid knots are rejected here; this is a host-side check. */
double hs_curve(unsigned adc, const HsSettings *s, bool literal_branch) {
    if (!s || adc > 4095) return NAN;
    int a=(int)s->cal[0]-32545, b=(int)s->cal[1]-32375;
    int c=(int)s->cal[2]-32196, x=(int)adc;
    if (!(0<a && a<b && b<c && c<770)) return NAN;
    if (x<=a) return x*140.0/a;
    if (x<b) return 140.0+(x-a)*100.0/(b-a);
    /* BHS 0x7488 followed by BLS 0x74A0 with flags preserved. */
    if (x<c && (!literal_branch || x>b)) return 240.0+(x-b)*100.0/(c-b);
    return 340.0+(x-c)*100.0/(770-c);
}

unsigned hs_profile(double volts) {
    return volts>16?20:volts>13?15:volts>10?12:volts>6?9:5;
}

/* 0x0800A168..A1D6. Numeric setting; do not assume actual watts. */
unsigned hs_power_cap(unsigned v, unsigned setting) {
    if (!(v==5 || v==9 || v==12 || v==15 || v==20)) return 0;
    double scale=v==20 ? (setting>65?340.0:275.0) : 325.0;
    return (unsigned)fmin(100.0,setting*scale/v/v);
}

/* Numeric part of 0x0800A83A..A93C. Excludes UI flags and units. */
double hs_display(double t, int target, int last) {
    if (!target) return t;
    if (t>target) return fmax(t-10.0,target);
    t+=10.0;
    if (t>=target) return target;
    if (last>t && last<t+20.0) return last;
    return t;
}

static double moving_mean(HsState *st, float x) {
    st->index=(st->index+1)%40;
    st->sum-=st->window[st->index];
    st->sum+=x;
    st->window[st->index]=x;
    return st->sum/40.0f;
}

/* Normal heating path, not the factory state machine. */
static unsigned calculate(HsState *st,int target,double measured,unsigned v,unsigned cap) {
    if (target-st->internal_target>50) st->internal_target+=30;
    else st->internal_target=target;
    double e=st->internal_target-measured, u;
    if (e>100) { e=100; u=100; }
    else if (e< -20) { e= -20; u=0; }
    else {
        double p=2.38*(e-st->previous);
        double i=0.81*e;
        double d=0.28*(e-2*st->previous+st->older);
        u=(p+i+d)*(v==9?4.5:v==12?3.0:v==15?2.0:1.0);
    }
    st->older=st->previous;
    st->previous=e;
    /* 0x0800A1E0..A258: when the power cap binds the counter may jump to 39.
       The activation flag is supplied externally, not inferred from reset. */
    if (st->start_active) {
        unsigned n=st->start_count;
        if (n<40) {
            double ceiling=n<10?15:n<20?22:n<30?30:37;
            u=fmin(u,ceiling);
            if (u>cap) st->start_count=39;
        }
        if (++st->start_count>=40) st->start_active=false;
    }
    return (unsigned)fmax(0,fmin(u,cap));
}

HsResult hs_step(HsState *st,const HsSettings *s,unsigned tip_adc,
                 unsigned bus_adc,int target,int last) {
    HsResult r={0};
    r.volts=hs_vbus(bus_adc);
    r.raw_c=hs_curve(tip_adc,s,true);
    r.high_adc=tip_adc>4000;
    /* Replay guard, intentionally stricter than the disassembly. */
    if (!st || !s || !isfinite(r.volts) || !isfinite(r.raw_c) ||
        !isfinite(s->correction) || r.high_adc || target<0 || target>450) return r;
    r.valid=true;
    r.profile=hs_profile(r.volts);
    r.cap=hs_power_cap(r.profile,s->power_setting);
    r.filtered_c=moving_mean(st,(float)r.raw_c);
    r.corrected_c=r.filtered_c+s->correction;
    r.display_c=hs_display(r.corrected_c,target,last);
    r.roll=s->roll;
    if (target && r.volts>=9.0 && r.volts<=20.1)
        r.command=calculate(st,target,r.corrected_c,r.profile,r.cap);
    return r;
}
