// Puts the moments of the deposits behind each PCaloHit of the configured calorimeter collections, as
// g4SimHits:<collection>Moments (std::vector<PCaloHitMoments>, parallel to the PCaloHits). Before its thread's first
// event it asks each collection's sensitive detector to keep them (CaloSD::setStoreMoments), which costs nothing when
// no producer asks. Added to g4SimHits by SimG4CMS.Calo.customiseCaloHitMoments.

#include "FWCore/Framework/interface/Event.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"
#include "FWCore/Utilities/interface/Exception.h"
#include "SimDataFormats/CaloHit/interface/PCaloHitMoments.h"
#include "SimG4CMS/Calo/interface/CaloSD.h"
#include "SimG4Core/Notification/interface/BeginOfEvent.h"
#include "SimG4Core/Notification/interface/Observer.h"
#include "SimG4Core/Watcher/interface/SimProducer.h"
#include "SimG4Core/Watcher/interface/SimWatcherFactory.h"

#include "G4SDManager.hh"

#include <memory>
#include <string>
#include <vector>

class CaloHitMomentsProducer : public SimProducer, public Observer<const BeginOfEvent*> {
public:
  explicit CaloHitMomentsProducer(edm::ParameterSet const& p)
      : collections_(p.getParameter<edm::ParameterSet>("CaloHitMomentsProducer")
                         .getParameter<std::vector<std::string>>("collections")) {
    for (auto const& name : collections_)
      produces<std::vector<PCaloHitMoments>>(name + "Moments");
  }

  void produce(edm::Event& event, edm::EventSetup const&) override {
    for (std::size_t i = 0; i < collections_.size(); ++i)
      event.put(std::make_unique<std::vector<PCaloHitMoments>>(detectors_[i]->hitMoments()),
                collections_[i] + "Moments");
  }

private:
  // Not at BeginOfRun, which the master thread signals: the sensitive detectors are per worker thread.
  void update(const BeginOfEvent*) override {
    if (!detectors_.empty())
      return;
    for (auto const& name : collections_) {
      auto* detector = dynamic_cast<CaloSD*>(G4SDManager::GetSDMpointer()->FindSensitiveDetector(name, false));
      if (detector == nullptr)
        throw cms::Exception("Configuration") << "CaloHitMomentsProducer: no calorimeter sensitive detector " << name;
      detector->setStoreMoments(true);
      detectors_.push_back(detector);
    }
  }

  const std::vector<std::string> collections_;
  std::vector<CaloSD*> detectors_;  // in the order of collections_
};

DEFINE_SIMWATCHER(CaloHitMomentsProducer);
