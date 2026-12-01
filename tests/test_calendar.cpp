#include "lunar/calendar.hpp"
#include "lunar/astro.hpp"
#include <cstdio>
using namespace lunar;
int fails=0;
void solar(int d,int m,int y,double tz,int ld,int lm,int ly,bool lp){
  auto l=to_lunar({d,m,y},tz);
  auto r = *l;
  bool ok=r.day==ld&&r.month==lm&&r.year==ly&&r.leap==lp; fails+=!ok;
  printf("%s %02d/%02d/%d tz%.0f -> %d/%d%s/%d (want %d/%d%s/%d)\n",ok?"OK  ":"FAIL",d,m,y,tz,r.day,r.month,r.leap?"L":"",r.year,ld,lm,lp?"L":"",ly);
}
void lun(int ld,int lm,int ly,bool lp,double tz,int d,int m,int y){
  auto r=to_solar({ld,lm,ly,lp},tz);
  bool ok=r&&r->day==d&&r->month==m&&r->year==y; fails+=!ok;
  printf("%s lunar %d/%d%s/%d -> %s",ok?"OK  ":"FAIL",ld,lm,lp?"L":"",ly,r?"":"nullopt\n");
  if(r) printf("%02d/%02d/%d (want %02d/%02d/%d)\n",r->day,r->month,r->year,d,m,y);
}
int main(){
  solar(10,2,2024,7,1,1,2024,false);
  solar(22,3,2023,7,1,2,2023,true);
  solar(25,7,2025,7,1,6,2025,true);
  solar(23,5,2020,7,1,4,2020,true);
  solar(27,1,1990,7,1,1,1990,false);
  solar(21,1,1985,7,1,1,1985,false);
  solar(20,2,1985,8,1,1,1985,false);
  solar(17,2,2007,7,1,1,2007,false);
  solar(18,2,2007,8,1,1,2007,false);
  lun(9,9,2018,false,7,17,10,2018);
  lun(9,9,2019,false,7,7,10,2019);
  lun(1,2,2023,true,7,22,3,2023);
  // round trip
  int rt=0, n=0;
  for(int j=jdn_from_date({1,1,1900}); j<=jdn_from_date({31,12,2100}); ++j){
    auto s=date_from_jdn(j); auto l=to_lunar(s,7.0); auto b=to_solar(*l,7.0); ++n;
    if(!b||!l||jdn_from_date(*b)!=j){ if(rt<3) printf("RT FAIL %d/%d/%d -> %d/%d%s/%d\n",s.day,s.month,s.year,(*l).day,(*l).month,(*l).leap?"L":"",(*l).year); ++rt; }
  }
  printf("round-trip 1900..2100: %d/%d fail\n",rt,n);
  fails += rt;
  auto bad=to_solar({1,3,2024,true},7.0);
  printf("leap month 3/2024 (không tồn tại): %s\n", bad? "TRẢ VỀ NGÀY (sai, phải nullopt)":"nullopt");
  fails += bad ? 1 : 0;
  return fails ? 1 : 0;
}
