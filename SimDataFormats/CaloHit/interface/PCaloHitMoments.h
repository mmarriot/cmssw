#ifndef SimDataFormats_PCaloHitMoments_H
#define SimDataFormats_PCaloHitMoments_H

// Where the energy of one PCaloHit was deposited: a collection of them is parallel to the PCaloHits of one calorimeter
// collection (CaloSD::setStoreMoments). Each Geant4 deposit sits at its step's midpoint, in global x and y. energy
// equals the PCaloHit's (GeV); x and y are the deposits' energy-weighted mean (cm) and cxx, cxy, cyy their
// energy-weighted central second moments (cm²), computed in double about the hit's first deposit (a hit of one deposit
// has exactly 0); cxx and cyy are clamped at 0 against rounding.
struct PCaloHitMoments {
  float energy;
  double x, y, cxx, cxy, cyy;
};

#endif
