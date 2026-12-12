#include "SimG4CMS/Calo/interface/CaloG4Hit.h"

#include <catch2/catch_all.hpp>

using Catch::Matchers::WithinAbs;
using Catch::Matchers::WithinRel;

TEST_CASE("CaloG4Hit moments", "[CaloG4Hit]") {
  SECTION("a known answer") {
    // e 1 at (1, 0) and e 3 at (5, 4): mean (4, 3); cxx = cyy = cxy = (1·9 + 3·1)/4 = 3
    CaloG4Hit hit;
    hit.addMoments(1., 1., 0.);
    hit.addMoments(3., 5., 4.);
    const auto m = hit.getMoments();
    CHECK(m[0] == 4.);
    CHECK(m[1] == 4.);
    CHECK(m[2] == 3.);
    CHECK(m[3] == 3.);
    CHECK(m[4] == 3.);
    CHECK(m[5] == 3.);
  }

  SECTION("one deposit far from the origin has exactly no spread") {
    CaloG4Hit hit;
    hit.addMoments(0.3, 1234.567, -987.654);
    hit.addMoments(0.2, 1234.567, -987.654);
    const auto m = hit.getMoments();
    CHECK(m[1] == 1234.567);
    CHECK(m[3] == 0.);
    CHECK(m[4] == 0.);
    CHECK(m[5] == 0.);
  }

  SECTION("a 1 µm spread at 1.5 m") {
    // two equal deposits 2 µm apart in x: cxx = (1e-3 mm)²
    CaloG4Hit hit;
    hit.addMoments(1., 1500., 0.);
    hit.addMoments(1., 1500.002, 0.);
    CHECK_THAT(hit.getMoments()[3], WithinRel(1e-6, 1e-6));
  }

  SECTION("merging hits equals one hit of all their deposits") {
    CaloG4Hit a, b, all;
    for (auto [e, x, y] : {std::array{1., 1000., 2000.}, std::array{2., 1001., 2003.}}) {
      a.addMoments(e, x, y);
      all.addMoments(e, x, y);
    }
    for (auto [e, x, y] : {std::array{0.5, 1010., 1990.}, std::array{1.5, 998., 2001.}}) {
      b.addMoments(e, x, y);
      all.addMoments(e, x, y);
    }
    a.addEnergyDeposit(b);
    const auto merged = a.getMoments(), direct = all.getMoments();
    for (std::size_t i = 0; i < merged.size(); ++i)
      CHECK_THAT(merged[i], WithinAbs(direct[i], 1e-9 * (1. + std::abs(direct[i]))));
  }

  SECTION("merging into a hit without moments takes the other's") {
    CaloG4Hit a, b;
    b.addMoments(2., 3., 4.);
    a.addEnergyDeposit(b);
    CHECK(a.getMoments() == b.getMoments());
  }
}
