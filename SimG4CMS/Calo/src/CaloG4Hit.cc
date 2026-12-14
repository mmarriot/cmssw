///////////////////////////////////////////////////////////////////////////////
// File: CaloG4Hit.cc
// Description: Transient Hit class for the calorimeters
///////////////////////////////////////////////////////////////////////////////
#include "SimG4CMS/Calo/interface/CaloG4Hit.h"
#include "FWCore/MessageLogger/interface/MessageLogger.h"
#include <algorithm>
#include <iostream>

#include <CLHEP/Units/SystemOfUnits.h>

G4ThreadLocal G4Allocator<CaloG4Hit>* fpCaloG4HitAllocator = nullptr;

CaloG4Hit::CaloG4Hit() {
  setEntry(0., 0., 0.);
  setEntryLocal(0., 0., 0.);
  elem = 0.;
  hadr = 0.;
  theIncidentEnergy = 0.;
}

//CaloG4Hit::~CaloG4Hit() {}

CaloG4Hit::CaloG4Hit(const CaloG4Hit& right) {
  entry = right.entry;
  entryLocal = right.entryLocal;
  pos = right.pos;
  elem = right.elem;
  hadr = right.hadr;
  theIncidentEnergy = right.theIncidentEnergy;
  moments = right.moments;
  momentsOrigin = right.momentsOrigin;
  hitID = right.hitID;
}

const CaloG4Hit& CaloG4Hit::operator=(const CaloG4Hit& right) {
  entry = right.entry;
  entryLocal = right.entryLocal;
  pos = right.pos;
  elem = right.elem;
  hadr = right.hadr;
  theIncidentEnergy = right.theIncidentEnergy;
  moments = right.moments;
  momentsOrigin = right.momentsOrigin;
  hitID = right.hitID;

  return *this;
}

void CaloG4Hit::addEnergyDeposit(double em, double hd) {
  elem += em;
  hadr += hd;
}

void CaloG4Hit::addEnergyDeposit(const CaloG4Hit& aHit) {
  addEnergyDeposit(aHit.getEM(), aHit.getHadr());
  auto const& m = aHit.moments;
  if (moments[0] == 0.) {
    moments = m;
    momentsOrigin = aHit.momentsOrigin;
    return;
  }
  // shift aHit's sums onto this hit's origin
  const double dx = aHit.momentsOrigin[0] - momentsOrigin[0];
  const double dy = aHit.momentsOrigin[1] - momentsOrigin[1];
  moments[0] += m[0];
  moments[1] += m[1] + m[0] * dx;
  moments[2] += m[2] + m[0] * dy;
  moments[3] += m[3] + 2. * dx * m[1] + m[0] * dx * dx;
  moments[4] += m[4] + dx * m[2] + dy * m[1] + m[0] * dx * dy;
  moments[5] += m[5] + 2. * dy * m[2] + m[0] * dy * dy;
}

void CaloG4Hit::addMoments(double e, double x, double y) {
  if (moments[0] == 0.)
    momentsOrigin = {x, y};
  const double u = x - momentsOrigin[0], v = y - momentsOrigin[1];
  moments[0] += e;
  moments[1] += e * u;
  moments[2] += e * v;
  moments[3] += e * u * u;
  moments[4] += e * u * v;
  moments[5] += e * v * v;
}

std::array<double, 6> CaloG4Hit::getMoments() const {
  const double e = moments[0], u = moments[1] / e, v = moments[2] / e;
  return {e,
          momentsOrigin[0] + u,
          momentsOrigin[1] + v,
          std::max(0., moments[3] / e - u * u),
          moments[4] / e - u * v,
          std::max(0., moments[5] / e - v * v)};
}

void CaloG4Hit::Print() { edm::LogVerbatim("CaloSim") << (*this); }

std::ostream& operator<<(std::ostream& os, const CaloG4Hit& hit) {
  os << " Data of this CaloG4Hit are:"
     << "\n"
     << " HitID: " << hit.getID() << "\n"
     << " EnergyDeposit of EM particles = " << hit.getEM() << "\n"
     << " EnergyDeposit of HD particles = " << hit.getHadr() << "\n"
     << " Energy of primary particle    = " << hit.getIncidentEnergy() / CLHEP::MeV << " (MeV)"
     << "\n"
     << " Entry point in Calorimeter (global) : " << hit.getEntry() << "   (local) " << hit.getEntryLocal() << "\n"
     << " Position of Hit (global) : " << hit.getPosition() << "\n"
     << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
  return os;
}
