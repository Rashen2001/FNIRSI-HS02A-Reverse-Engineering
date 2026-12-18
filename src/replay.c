#include "hs02a.h"
#include <stdio.h>
int main(void) {
    HsSettings settings=hs_defaults();
    HsState state={0};
    unsigned tip,bus;
    int set,last=0,n;
    puts("tip_adc,bus_adc,target,valid,volts,raw_c,filtered_c,display_c,cap,command");
    while ((n=scanf("%u %u %d",&tip,&bus,&set))==3) {
        HsResult r=hs_step(&state,&settings,tip,bus,set,last);
        printf("%u,%u,%d,%d,%.4f,%.4f,%.4f,%.4f,%u,%u\n",
               tip,bus,set,r.valid,r.volts,r.raw_c,r.filtered_c,r.display_c,r.cap,r.command);
        if (r.valid) last=(int)r.display_c;
    }
    return n==EOF?0:1;
}
