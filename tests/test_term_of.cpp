#include "lunar/solar_terms.hpp"
#include "lunar/astro.hpp"
#include <cstdio>
using namespace lunar;
int main(){
  int bad=0,n=0;
  for(int y=1900;y<=2100;++y){
    auto cur=solar_term(y,7.0), prev=solar_term(y-1,7.0);
    for(int j=jdn_from_date({1,1,y}); j<=jdn_from_date({31,12,y}); ++j,++n){
      SolarDate d=date_from_jdn(j); SolarTerm got=term_of(d,7.0);
      // tiết đang hiệu lực = phần tử cuối cùng có date <= d
      SolarTerm want=prev[23];
      for(auto&e:cur) if(jdn_from_date(e.date)<=j) want=e;
      if(!(got.index==want.index && got.name==want.name && got.date==want.date)){
        if(bad<5) printf("%02d/%02d/%d: got %d %02d/%02d/%d want %d %02d/%02d/%d\n",d.day,d.month,d.year,got.index,got.date.day,got.date.month,got.date.year,want.index,want.date.day,want.date.month,want.date.year);
        ++bad;}
    }
  }
  printf("bad=%d/%d\n",bad,n);
  return bad ? 1 : 0;
}

