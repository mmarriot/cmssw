#ifndef SimDataFormats_PCaloHitMoments_H
#define SimDataFormats_PCaloHitMoments_H

// Energy-weighted spread of the Geant4 deposits behind one PCaloHit, in global x and y.
// A collection is parallel to the PCaloHits of one calorimeter collection (see CaloSD::setStoreMoments).
// energy in GeV, mean (x, y) in cm, central second moments in cm^2.
struct PCaloHitMoments {
  float energy;
  double x, y, cxx, cxy, cyy;
};

#endif
