#ifndef SOLAR_TERMS_HPP_
#define SOLAR_TERMS_HPP_

#include "types.hpp"

namespace lunar {

std::array<SolarTerm, 24> solar_term(int year, double tz);
SolarTerm term_of(SolarDate d, double tz);

}

#endif // SOLAR_TERMS_HPP_
