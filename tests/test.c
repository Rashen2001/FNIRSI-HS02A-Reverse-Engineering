#include "hs02a.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
int main(void) {
    HsSettings s=hs_defaults();
    assert(hs_curve(223,&s,true)==140);
    assert(hs_curve(572,&s,true)==340);
    assert(hs_curve(770,&s,true)==440);
    assert(fabs(hs_curve(393,&s,true)-249.595959596)<1e-7);
    assert(hs_curve(393,&s,false)==240);
    for (unsigned x=1;x<=4095;x++)
        assert(hs_curve(x,&s,false)>hs_curve(x-1,&s,false));
    assert(hs_profile(16)==15 && hs_profile(16.01)==20);
    assert(hs_profile(6)==5 && hs_profile(10)==9 && hs_profile(13)==12);
    assert(hs_power_cap(20,65)==44 && hs_power_cap(20,66)==56);
    assert(hs_power_cap(15,65)==93 && hs_power_cap(9,65)==100);
    assert(hs_display(343,350,330)==350 && hs_display(360,350,350)==350);
    assert(hs_display(310,350,330)==330);
    HsState st={0};
    HsResult r={0};
    for (int i=0;i<50;i++) r=hs_step(&st,&s,572,2257,350,350);
    assert(r.filtered_c==340 && r.display_c==350 && r.command==8);
    assert(!hs_step(&st,&s,4001,2257,350,350).valid);
    assert(hs_step(&st,&s,223,564,350,0).command==0);
    assert(hs_step(&st,&s,223,2257,0,0).command==0);
    for (unsigned i=0;i<4000;i++){
        r=hs_step(&st,&s,i,2257,350,0);
        assert(r.valid && r.command<=r.cap && r.cap<=100);
    }
    s.cal[0]=0;
    assert(isnan(hs_curve(223,&s,true)));
    puts("C tests passed");
}
